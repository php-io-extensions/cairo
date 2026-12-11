#include "runtime.h"
#include "cairo-pdf.h"
#include "cairo-ps.h"
#include "cairo-svg.h"
#include "cairo-script.h"
#include "cairo-ft.h"
#include "zend_exceptions.h"
#include "zend_interfaces.h"

ZEND_DECLARE_MODULE_GLOBALS(cairo)

zend_class_entry *phpcairo_ce_cairo_t;
zend_class_entry *phpcairo_ce_cairo_surface_t;
zend_class_entry *phpcairo_ce_cairo_device_t;
zend_class_entry *phpcairo_ce_cairo_pattern_t;
zend_class_entry *phpcairo_ce_cairo_font_face_t;
zend_class_entry *phpcairo_ce_cairo_scaled_font_t;
zend_class_entry *phpcairo_ce_cairo_region_t;
zend_class_entry *phpcairo_ce_cairo_font_options_t;
zend_class_entry *phpcairo_ce_cairo_path_t;
zend_class_entry *phpcairo_ce_cairo_rectangle_list_t;

zend_class_entry *phpcairo_ce_cairo_path_data_t;
zend_class_entry *phpcairo_ce_cairo_matrix_t;
zend_class_entry *phpcairo_ce_cairo_user_data_key_t;
zend_class_entry *phpcairo_ce_cairo_rectangle_int_t;
zend_class_entry *phpcairo_ce_cairo_rectangle_t;
zend_class_entry *phpcairo_ce_cairo_glyph_t;
zend_class_entry *phpcairo_ce_cairo_text_cluster_t;
zend_class_entry *phpcairo_ce_cairo_text_extents_t;
zend_class_entry *phpcairo_ce_cairo_font_extents_t;

#ifdef PHPCAIRO_PROBES
/* A probe build only: env PHPCAIRO_PROBE_OFF names the one kept refusal tests/Probes turns off. */
bool phpcairo_probe_off(const char *id)
{
	const char *off = getenv("PHPCAIRO_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif

/* ---- records ------------------------------------------------------------------------------------------------- */

#ifdef ZTS
static MUTEX_T phpcairo_rec_mutex;
# define REC_LOCK() tsrm_mutex_lock(phpcairo_rec_mutex)
# define REC_UNLOCK() tsrm_mutex_unlock(phpcairo_rec_mutex)
# define REC_ME() ((void *) ZEND_MODULE_GLOBALS_BULK(cairo))
#else
# define REC_LOCK() ((void) 0)
# define REC_UNLOCK() ((void) 0)
# define REC_ME() ((void *) &cairo_globals)
#endif

void phpcairo_rec_lock_init(void)
{
#ifdef ZTS
	phpcairo_rec_mutex = tsrm_mutex_alloc();
#endif
}

void phpcairo_rec_lock_destroy(void)
{
#ifdef ZTS
	tsrm_mutex_free(phpcairo_rec_mutex);
#endif
}

/* ---- locks PHP holds ----------------------------------------------------------------------------------------- */

typedef struct {
	zend_long count;
	phpcairo_held_kind kind;
	void *obj;                        /* the binding's reference: a cairo_device_t * or a cairo_scaled_font_t * */
} phpcairo_held;

static HashTable phpcairo_helds;      /* key address => phpcairo_held *, persistent, under REC_LOCK */

void phpcairo_held_init(void)
{
	zend_hash_init(&phpcairo_helds, 8, NULL, NULL, 1);
}

void phpcairo_held_destroy(void)
{
	phpcairo_held *held;

	ZEND_HASH_FOREACH_PTR(&phpcairo_helds, held) {
		pefree(held, 1);
	} ZEND_HASH_FOREACH_END();
	zend_hash_destroy(&phpcairo_helds);
}

void phpcairo_held_add(phpcairo_held_kind kind, void *key, void *obj)
{
	phpcairo_held *held;

	REC_LOCK();
	held = zend_hash_index_find_ptr(&phpcairo_helds, (zend_ulong) (uintptr_t) key);
	if (held == NULL) {
		held = pemalloc(sizeof(*held), 1);
		held->count = 0;
		held->kind = kind;
		held->obj = kind == PHPCAIRO_HELD_DEVICE
			? (void *) cairo_device_reference((cairo_device_t *) obj)
			: (void *) cairo_scaled_font_reference((cairo_scaled_font_t *) obj);
		zend_hash_index_add_new_ptr(&phpcairo_helds, (zend_ulong) (uintptr_t) key, held);
	}
	held->count++;
	REC_UNLOCK();
}

zend_long phpcairo_held_count(void *key)
{
	phpcairo_held *held;
	zend_long count;

	REC_LOCK();
	held = zend_hash_index_find_ptr(&phpcairo_helds, (zend_ulong) (uintptr_t) key);
	count = held != NULL ? held->count : 0;
	REC_UNLOCK();
	return count;
}

void *phpcairo_held_take(void *key, phpcairo_held_kind *kind)
{
	phpcairo_held *held;
	void *obj = NULL;

	REC_LOCK();
	held = zend_hash_index_find_ptr(&phpcairo_helds, (zend_ulong) (uintptr_t) key);
	if (held != NULL && --held->count == 0) {
		obj = held->obj;
		*kind = held->kind;
		zend_hash_index_del(&phpcairo_helds, (zend_ulong) (uintptr_t) key);
		pefree(held, 1);
	}
	REC_UNLOCK();
	return obj;
}

void phpcairo_held_drop(phpcairo_held_kind kind, void *obj)
{
	if (kind == PHPCAIRO_HELD_DEVICE) {
		cairo_device_destroy((cairo_device_t *) obj);
	} else {
		cairo_scaled_font_destroy((cairo_scaled_font_t *) obj);
	}
}

static zend_cairo_globals *phpcairo_owner_globals(void *owner)
{
	return (zend_cairo_globals *) owner;
}

static void rec_unlink(phpcairo_rec **head, phpcairo_rec *rec)
{
	if (rec->prev != NULL) {
		rec->prev->next = rec->next;
	} else {
		*head = rec->next;
	}
	if (rec->next != NULL) {
		rec->next->prev = rec->prev;
	}
	rec->prev = rec->next = NULL;
}

static void rec_push(phpcairo_rec **head, phpcairo_rec *rec)
{
	rec->prev = NULL;
	rec->next = *head;
	if (*head != NULL) {
		(*head)->prev = rec;
	}
	*head = rec;
}

/* The values a record holds, moved out of it into vals (PHPCAIRO_REC_VALUES + 1 slots: the last one the bytes). */
static void rec_take(phpcairo_rec *rec, zval *vals)
{
	for (int i = 0; i < PHPCAIRO_REC_VALUES; i++) {
		ZVAL_COPY_VALUE(&vals[i], &rec->v[i]);
		ZVAL_UNDEF(&rec->v[i]);
	}
	ZVAL_UNDEF(&vals[PHPCAIRO_REC_VALUES]);
}

/* The record's memory: the struct and the bytes it keeps for cairo. */
static void rec_dispose(phpcairo_rec *rec)
{
	if (rec->bytes != NULL) {
		free(rec->bytes);
	}
	pefree(rec, 1);
}

static void rec_release(zval *vals)
{
	for (int i = 0; i <= PHPCAIRO_REC_VALUES; i++) {
		zval_ptr_dtor(&vals[i]);
	}
}

/* Records other threads handed back to this one: their values released, the records freed. */
static void rec_drain(void)
{
	phpcairo_rec *list;

	REC_LOCK();
	list = PHPCAIRO_G(pending);
	PHPCAIRO_G(pending) = NULL;
	REC_UNLOCK();
	while (list != NULL) {
		phpcairo_rec *next = list->next;
		zval vals[PHPCAIRO_REC_VALUES + 1];

		rec_take(list, vals);
		rec_dispose(list);
		rec_release(vals);
		list = next;
	}
}

phpcairo_rec *phpcairo_rec_new(void)
{
	phpcairo_rec *rec = pecalloc(1, sizeof(phpcairo_rec), 1);

	if (PHPCAIRO_G(pending) != NULL) {
		rec_drain();
	}
	for (int i = 0; i < PHPCAIRO_REC_VALUES; i++) {
		ZVAL_UNDEF(&rec->v[i]);
	}
	rec->owner = REC_ME();
	REC_LOCK();
	rec_push(&PHPCAIRO_G(live), rec);
	REC_UNLOCK();

	return rec;
}

bool phpcairo_rec_bytes(phpcairo_rec *rec, zend_string *data, unsigned long length)
{
	/* malloc(), not PHP's allocator: a length PHP's persistent allocator cannot give ends the process there. */
	rec->bytes = malloc(length > 0 ? length : 1);
	if (rec->bytes == NULL) {
		return false;
	}
	memcpy(rec->bytes, ZSTR_VAL(data), MIN(ZSTR_LEN(data), length));
	if (length > ZSTR_LEN(data)) {
		memset(rec->bytes + ZSTR_LEN(data), 0, length - ZSTR_LEN(data));
	}
	return true;
}

phpcairo_rec *phpcairo_rec_dead(void)
{
	phpcairo_rec *rec = pecalloc(1, sizeof(phpcairo_rec), 1);

	for (int i = 0; i < PHPCAIRO_REC_VALUES; i++) {
		ZVAL_UNDEF(&rec->v[i]);
	}
	return rec;
}

bool phpcairo_rec_here(phpcairo_rec *rec)
{
	return rec != NULL && rec->owner != NULL && rec->owner == REC_ME();
}

void phpcairo_rec_free(void *p)
{
	phpcairo_rec *rec = p;
	zval vals[PHPCAIRO_REC_VALUES + 1];

	if (rec == NULL) {
		return;
	}
	REC_LOCK();
	if (rec->owner == NULL) {
		REC_UNLOCK();
		rec_dispose(rec);
		return;
	}
	if (rec->owner != REC_ME()) {
		zend_cairo_globals *owner = phpcairo_owner_globals(rec->owner);

		rec_unlink(&owner->live, rec);
		rec_push(&owner->pending, rec);
		REC_UNLOCK();
		return;
	}
	rec_unlink(&PHPCAIRO_G(live), rec);
	REC_UNLOCK();
	rec_take(rec, vals);
	rec_dispose(rec);
	rec_release(vals);
}

void phpcairo_rec_shutdown(void)
{
	phpcairo_rec *rec, *live, *pending;
	size_t n = 0, i = 0;
	zval *vals;

	REC_LOCK();
	live = PHPCAIRO_G(live);
	pending = PHPCAIRO_G(pending);
	PHPCAIRO_G(live) = NULL;
	PHPCAIRO_G(pending) = NULL;
	for (rec = live; rec != NULL; rec = rec->next) {
		n++;
	}
	for (rec = pending; rec != NULL; rec = rec->next) {
		n++;
	}
	vals = n > 0 ? safe_emalloc(n, sizeof(zval) * (PHPCAIRO_REC_VALUES + 1), 0) : NULL;
	/* Live records stay for cairo to free, dead: nothing reads them after this. */
	for (rec = live; rec != NULL; ) {
		phpcairo_rec *next = rec->next;

		rec_take(rec, &vals[i++ * (PHPCAIRO_REC_VALUES + 1)]);
		rec->owner = NULL;
		rec->prev = rec->next = NULL;
		rec = next;
	}
	REC_UNLOCK();
	for (rec = pending; rec != NULL; ) {
		phpcairo_rec *next = rec->next;

		rec_take(rec, &vals[i++ * (PHPCAIRO_REC_VALUES + 1)]);
		rec_dispose(rec);
		rec = next;
	}
	for (size_t j = 0; j < i; j++) {
		rec_release(&vals[j * (PHPCAIRO_REC_VALUES + 1)]);
	}
	if (vals != NULL) {
		efree(vals);
	}
}

bool phpcairo_call(phpcairo_rec *rec, zval *callable, zval *rv, uint32_t argc, zval *argv)
{
	zval fn;
	bool ok;

	ZVAL_UNDEF(rv);
	if (!phpcairo_rec_here(rec) || EG(exception) != NULL || Z_ISUNDEF_P(callable) || Z_TYPE_P(callable) == IS_NULL) {
		return false;
	}
	ZVAL_COPY(&fn, callable);
	ok = call_user_function(NULL, NULL, &fn, rv, argc, argv) == SUCCESS && EG(exception) == NULL;
	zval_ptr_dtor(&fn);

	return ok;
}

/* ---- handles ------------------------------------------------------------------------------------------------- */

static zend_object_handlers phpcairo_handle_handlers;
static zend_object_handlers phpcairo_record_handlers;
static zend_object_handlers phpcairo_struct_handlers;

static void *kind_reference(zend_class_entry *ce, void *ptr)
{
	if (ce == phpcairo_ce_cairo_t) return cairo_reference(ptr);
	if (ce == phpcairo_ce_cairo_surface_t) return cairo_surface_reference(ptr);
	if (ce == phpcairo_ce_cairo_device_t) return cairo_device_reference(ptr);
	if (ce == phpcairo_ce_cairo_pattern_t) return cairo_pattern_reference(ptr);
	if (ce == phpcairo_ce_cairo_font_face_t) return cairo_font_face_reference(ptr);
	if (ce == phpcairo_ce_cairo_scaled_font_t) return cairo_scaled_font_reference(ptr);
	if (ce == phpcairo_ce_cairo_region_t) return cairo_region_reference(ptr);
	return ptr;
}

static void kind_destroy(zend_class_entry *ce, void *ptr)
{
	if (ce == phpcairo_ce_cairo_t) cairo_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_surface_t) cairo_surface_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_device_t) cairo_device_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_pattern_t) cairo_pattern_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_font_face_t) cairo_font_face_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_scaled_font_t) cairo_scaled_font_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_region_t) cairo_region_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_font_options_t) cairo_font_options_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_path_t) cairo_path_destroy(ptr);
	else if (ce == phpcairo_ce_cairo_rectangle_list_t) cairo_rectangle_list_destroy(ptr);
}

static zend_object *phpcairo_create_object(zend_class_entry *ce)
{
	phpcairo_handle *intern = zend_object_alloc(sizeof(phpcairo_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = (ce == phpcairo_ce_cairo_path_t || ce == phpcairo_ce_cairo_rectangle_list_t)
		? &phpcairo_record_handlers : &phpcairo_handle_handlers;
	intern->ptr = NULL;
	intern->owned = false;

	return &intern->std;
}

static void phpcairo_free_object(zend_object *object)
{
	phpcairo_handle *intern = phpcairo_handle_from(object);
	void *ptr = intern->ptr;

	intern->ptr = NULL;
	if (ptr != NULL && intern->owned) {
		kind_destroy(object->ce, ptr);
	}
	zend_object_std_dtor(object);
}

static void phpcairo_handles_init(void)
{
	memcpy(&phpcairo_handle_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	phpcairo_handle_handlers.offset = XtOffsetOf(phpcairo_handle, std);
	phpcairo_handle_handlers.free_obj = phpcairo_free_object;
	phpcairo_handle_handlers.clone_obj = NULL;
	memcpy(&phpcairo_record_handlers, &phpcairo_handle_handlers, sizeof(zend_object_handlers));
	memcpy(&phpcairo_struct_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
}

static void phpcairo_handle_setup(zend_class_entry *ce)
{
	ce->create_object = phpcairo_create_object;
	ce->default_object_handlers = &phpcairo_handle_handlers;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE;
}

static void phpcairo_struct_setup(zend_class_entry *ce)
{
	ce->default_object_handlers = &phpcairo_struct_handlers;
}

void phpcairo_adopt(zval *rv, void *ptr, zend_class_entry *ce)
{
	phpcairo_handle *intern;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	object_init_ex(rv, ce);
	intern = phpcairo_handle_from(Z_OBJ_P(rv));
	intern->ptr = ptr;
	intern->owned = true;
}

void phpcairo_scoped(zval *rv, void *ptr, zend_class_entry *ce)
{
	phpcairo_handle *intern;

	object_init_ex(rv, ce);
	intern = phpcairo_handle_from(Z_OBJ_P(rv));
	intern->ptr = ptr;
	intern->owned = false;
}

void phpcairo_unscope(zval *rv)
{
	phpcairo_forget(rv);
	zval_ptr_dtor(rv);
}

void phpcairo_borrow(zval *rv, void *ptr, zend_class_entry *ce)
{
	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	phpcairo_adopt(rv, kind_reference(ce, ptr), ce);
}

void *phpcairo_ptr(zval *zv)
{
	return phpcairo_handle_from(Z_OBJ_P(zv))->ptr;
}

void *phpcairo_live(zval *zv, uint32_t arg_num)
{
	void *ptr = phpcairo_handle_from(Z_OBJ_P(zv))->ptr;

	if (!PHPCAIRO_PROBE_OFF("cairo-null-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, "holds NULL: its *_destroy() released it, the callback that gave it returned, or it was made from address 0"); /* binding:cairo-null-handle */
	}
	return ptr;
}

void phpcairo_destroy(zval *zv)
{
	phpcairo_handle *intern = phpcairo_handle_from(Z_OBJ_P(zv));
	zend_class_entry *ce = Z_OBJCE_P(zv);
	void *ptr = intern->ptr;
	bool owned = intern->owned;

	intern->ptr = NULL;
	intern->owned = false;
	if (owned || ce == phpcairo_ce_cairo_font_options_t || ce == phpcairo_ce_cairo_path_t || ce == phpcairo_ce_cairo_rectangle_list_t) {
		kind_destroy(ce, ptr);
	}
}

void phpcairo_forget(zval *zv)
{
	phpcairo_handle *intern = phpcairo_handle_from(Z_OBJ_P(zv));

	intern->ptr = NULL;
	intern->owned = false;
}

/* ---- struct copies ------------------------------------------------------------------------------------------- */

/* Property slot i of a struct object, dereferenced; NULL with the engine's error pending when it was unset(). */
static zval *slot(zend_object *obj, uint32_t i)
{
	zval *p = OBJ_PROP_NUM(obj, i);

	ZVAL_DEREF(p);
	if (Z_ISUNDEF_P(p)) {
		zend_property_info *info = obj->ce->properties_info_table[i];
		zval tmp;

		zend_read_property_ex(obj->ce, obj, info->name, false, &tmp);
		return NULL;
	}
	return p;
}

static bool slot_double(zend_object *obj, uint32_t i, double *out)
{
	zval *p = slot(obj, i);

	if (p == NULL) {
		return false;
	}
	*out = zval_get_double(p);
	return true;
}

static bool slot_long(zend_object *obj, uint32_t i, zend_long *out)
{
	zval *p = slot(obj, i);

	if (p == NULL) {
		return false;
	}
	*out = zval_get_long(p);
	return true;
}

static void slot_set_double(zend_object *obj, uint32_t i, double value)
{
	zval *p = OBJ_PROP_NUM(obj, i);

	if (Z_ISREF_P(p)) {
		zend_try_assign_typed_ref_double(Z_REF_P(p), value);
		return;
	}
	zval_ptr_dtor(p);
	ZVAL_DOUBLE(p, value);
}

static void slot_set_long(zend_object *obj, uint32_t i, zend_long value)
{
	zval *p = OBJ_PROP_NUM(obj, i);

	if (Z_ISREF_P(p)) {
		zend_try_assign_typed_ref_long(Z_REF_P(p), value);
		return;
	}
	zval_ptr_dtor(p);
	ZVAL_LONG(p, value);
}

static void slot_set_array(zend_object *obj, uint32_t i, zval *arr)
{
	zval *p = OBJ_PROP_NUM(obj, i);

	if (Z_ISREF_P(p)) {
		zend_try_assign_typed_ref(Z_REF_P(p), arr);
		return;
	}
	zval_ptr_dtor(p);
	ZVAL_COPY_VALUE(p, arr);
}

bool phpcairo_matrix_in(zval *obj, cairo_matrix_t *out)
{
	zend_object *o = Z_OBJ_P(obj);

	return slot_double(o, 0, &out->xx) && slot_double(o, 1, &out->yx) && slot_double(o, 2, &out->xy)
		&& slot_double(o, 3, &out->yy) && slot_double(o, 4, &out->x0) && slot_double(o, 5, &out->y0);
}

void phpcairo_matrix_out(zval *obj, const cairo_matrix_t *in)
{
	zend_object *o = Z_OBJ_P(obj);

	slot_set_double(o, 0, in->xx);
	slot_set_double(o, 1, in->yx);
	slot_set_double(o, 2, in->xy);
	slot_set_double(o, 3, in->yy);
	slot_set_double(o, 4, in->x0);
	slot_set_double(o, 5, in->y0);
}

bool phpcairo_rectangle_int_in(zval *obj, cairo_rectangle_int_t *out)
{
	zend_object *o = Z_OBJ_P(obj);
	zend_long x, y, w, h;

	if (!slot_long(o, 0, &x) || !slot_long(o, 1, &y) || !slot_long(o, 2, &w) || !slot_long(o, 3, &h)) {
		return false;
	}
	out->x = (int) x;
	out->y = (int) y;
	out->width = (int) w;
	out->height = (int) h;
	return true;
}

void phpcairo_rectangle_int_out(zval *obj, const cairo_rectangle_int_t *in)
{
	zend_object *o = Z_OBJ_P(obj);

	slot_set_long(o, 0, in->x);
	slot_set_long(o, 1, in->y);
	slot_set_long(o, 2, in->width);
	slot_set_long(o, 3, in->height);
}

void phpcairo_rectangle_int_new(zval *rv, const cairo_rectangle_int_t *in)
{
	object_init_ex(rv, phpcairo_ce_cairo_rectangle_int_t);
	phpcairo_rectangle_int_out(rv, in);
}

bool phpcairo_rectangle_in(zval *obj, cairo_rectangle_t *out)
{
	zend_object *o = Z_OBJ_P(obj);

	return slot_double(o, 0, &out->x) && slot_double(o, 1, &out->y) && slot_double(o, 2, &out->width)
		&& slot_double(o, 3, &out->height);
}

void phpcairo_rectangle_out(zval *obj, const cairo_rectangle_t *in)
{
	zend_object *o = Z_OBJ_P(obj);

	slot_set_double(o, 0, in->x);
	slot_set_double(o, 1, in->y);
	slot_set_double(o, 2, in->width);
	slot_set_double(o, 3, in->height);
}

void phpcairo_rectangle_new(zval *rv, const cairo_rectangle_t *in)
{
	object_init_ex(rv, phpcairo_ce_cairo_rectangle_t);
	phpcairo_rectangle_out(rv, in);
}

bool phpcairo_text_extents_in(zval *obj, cairo_text_extents_t *out)
{
	zend_object *o = Z_OBJ_P(obj);

	return slot_double(o, 0, &out->x_bearing) && slot_double(o, 1, &out->y_bearing) && slot_double(o, 2, &out->width)
		&& slot_double(o, 3, &out->height) && slot_double(o, 4, &out->x_advance) && slot_double(o, 5, &out->y_advance);
}

void phpcairo_text_extents_out(zval *obj, const cairo_text_extents_t *in)
{
	zend_object *o = Z_OBJ_P(obj);

	slot_set_double(o, 0, in->x_bearing);
	slot_set_double(o, 1, in->y_bearing);
	slot_set_double(o, 2, in->width);
	slot_set_double(o, 3, in->height);
	slot_set_double(o, 4, in->x_advance);
	slot_set_double(o, 5, in->y_advance);
}

void phpcairo_text_extents_new(zval *rv, const cairo_text_extents_t *in)
{
	object_init_ex(rv, phpcairo_ce_cairo_text_extents_t);
	phpcairo_text_extents_out(rv, in);
}

bool phpcairo_font_extents_in(zval *obj, cairo_font_extents_t *out)
{
	zend_object *o = Z_OBJ_P(obj);

	return slot_double(o, 0, &out->ascent) && slot_double(o, 1, &out->descent) && slot_double(o, 2, &out->height)
		&& slot_double(o, 3, &out->max_x_advance) && slot_double(o, 4, &out->max_y_advance);
}

void phpcairo_font_extents_out(zval *obj, const cairo_font_extents_t *in)
{
	zend_object *o = Z_OBJ_P(obj);

	slot_set_double(o, 0, in->ascent);
	slot_set_double(o, 1, in->descent);
	slot_set_double(o, 2, in->height);
	slot_set_double(o, 3, in->max_x_advance);
	slot_set_double(o, 4, in->max_y_advance);
}

void phpcairo_font_extents_new(zval *rv, const cairo_font_extents_t *in)
{
	object_init_ex(rv, phpcairo_ce_cairo_font_extents_t);
	phpcairo_font_extents_out(rv, in);
}

/* ---- lists --------------------------------------------------------------------------------------------------- */

/* The struct object at list position n, or NULL with a TypeError naming the parameter and the class. */
static zend_object *list_struct(zval *el, zend_class_entry *ce, uint32_t arg_num, uint32_t n)
{
	ZVAL_DEREF(el);
	if (Z_TYPE_P(el) != IS_OBJECT || Z_OBJCE_P(el) != ce) {
		zend_argument_type_error(arg_num, "must be a list of %s, element %u is %s", ZSTR_VAL(ce->name), n, zend_zval_value_name(el));
		return NULL;
	}
	return Z_OBJ_P(el);
}

bool phpcairo_glyphs_in(zval *arg, int count, uint32_t arg_num, cairo_glyph_t **out, bool *owned)
{
	cairo_glyph_t *glyphs;
	zval *el;
	uint32_t n = 0;

	*owned = false;
	if (Z_TYPE_P(arg) == IS_LONG) {
		*out = (cairo_glyph_t *) (uintptr_t) Z_LVAL_P(arg);
		return true;
	}
	if (count <= 0) {
		*out = NULL;
		return true;
	}
	glyphs = safe_emalloc((size_t) count, sizeof(cairo_glyph_t), 0);
	memset(glyphs, 0, (size_t) count * sizeof(cairo_glyph_t));
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(arg), el) {
		zend_object *o;
		zend_long index;

		if (n >= (uint32_t) count) {
			break;
		}
		o = list_struct(el, phpcairo_ce_cairo_glyph_t, arg_num, n);
		if (o == NULL || !slot_long(o, 0, &index) || !slot_double(o, 1, &glyphs[n].x) || !slot_double(o, 2, &glyphs[n].y)) {
			efree(glyphs);
			return false;
		}
		glyphs[n].index = (unsigned long) index;
		n++;
	} ZEND_HASH_FOREACH_END();
	*out = glyphs;
	*owned = true;
	return true;
}

bool phpcairo_clusters_in(zval *arg, int count, uint32_t arg_num, cairo_text_cluster_t **out, bool *owned)
{
	cairo_text_cluster_t *clusters;
	zval *el;
	uint32_t n = 0;

	*owned = false;
	if (Z_TYPE_P(arg) == IS_LONG) {
		*out = (cairo_text_cluster_t *) (uintptr_t) Z_LVAL_P(arg);
		return true;
	}
	if (count <= 0) {
		*out = NULL;
		return true;
	}
	clusters = safe_emalloc((size_t) count, sizeof(cairo_text_cluster_t), 0);
	memset(clusters, 0, (size_t) count * sizeof(cairo_text_cluster_t));
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(arg), el) {
		zend_object *o;
		zend_long bytes, glyphs;

		if (n >= (uint32_t) count) {
			break;
		}
		o = list_struct(el, phpcairo_ce_cairo_text_cluster_t, arg_num, n);
		if (o == NULL || !slot_long(o, 0, &bytes) || !slot_long(o, 1, &glyphs)) {
			efree(clusters);
			return false;
		}
		clusters[n].num_bytes = (int) bytes;
		clusters[n].num_glyphs = (int) glyphs;
		n++;
	} ZEND_HASH_FOREACH_END();
	*out = clusters;
	*owned = true;
	return true;
}

bool phpcairo_rectangles_int_in(zval *arg, int count, uint32_t arg_num, cairo_rectangle_int_t **out, bool *owned)
{
	cairo_rectangle_int_t *rects;
	zval *el;
	uint32_t n = 0;

	*owned = false;
	if (Z_TYPE_P(arg) == IS_LONG) {
		*out = (cairo_rectangle_int_t *) (uintptr_t) Z_LVAL_P(arg);
		return true;
	}
	if (count <= 0) {
		*out = NULL;
		return true;
	}
	rects = safe_emalloc((size_t) count, sizeof(cairo_rectangle_int_t), 0);
	memset(rects, 0, (size_t) count * sizeof(cairo_rectangle_int_t));
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(arg), el) {
		zval obj;

		if (n >= (uint32_t) count) {
			break;
		}
		if (list_struct(el, phpcairo_ce_cairo_rectangle_int_t, arg_num, n) == NULL) {
			efree(rects);
			return false;
		}
		ZVAL_DEREF(el);
		ZVAL_COPY_VALUE(&obj, el);
		if (!phpcairo_rectangle_int_in(&obj, &rects[n])) {
			efree(rects);
			return false;
		}
		n++;
	} ZEND_HASH_FOREACH_END();
	*out = rects;
	*owned = true;
	return true;
}

double *phpcairo_doubles_in(HashTable *list, int count)
{
	double *values;
	zval *el;
	int n = 0;

	if (count <= 0) {
		return NULL;
	}
	values = safe_emalloc((size_t) count, sizeof(double), 0);
	memset(values, 0, (size_t) count * sizeof(double));
	ZEND_HASH_FOREACH_VAL(list, el) {
		if (n >= count) {
			break;
		}
		values[n++] = zval_get_double(el);
	} ZEND_HASH_FOREACH_END();
	return values;
}

const char *phpcairo_bytes_in(zend_string *s, int length, char **pad)
{
	*pad = NULL;
	if (length < 0 || (size_t) length <= ZSTR_LEN(s)) {
		return ZSTR_VAL(s);
	}
	*pad = ecalloc(1, (size_t) length + 1);
	memcpy(*pad, ZSTR_VAL(s), ZSTR_LEN(s));
	return *pad;
}

/* ---- by-reference outputs ------------------------------------------------------------------------------------- */

void phpcairo_set_double(zval *ref, double value)
{
	ZEND_TRY_ASSIGN_REF_DOUBLE(ref, value);
}

void phpcairo_set_long(zval *ref, zend_long value)
{
	ZEND_TRY_ASSIGN_REF_LONG(ref, value);
}

double phpcairo_get_double(zval *ref)
{
	return zval_get_double(Z_REFVAL_P(ref));
}

zend_long phpcairo_get_long(zval *ref)
{
	return zval_get_long(Z_REFVAL_P(ref));
}

/* ---- cairo_path_t, cairo_rectangle_list_t ---------------------------------------------------------------------- */

static void path_data_new(zval *rv, const cairo_path_data_t *d)
{
	zval header, point;

	object_init_ex(rv, phpcairo_ce_cairo_path_data_t);
	array_init_size(&header, 2);
	add_assoc_long(&header, "type", d->header.type);
	add_assoc_long(&header, "length", d->header.length);
	array_init_size(&point, 2);
	add_assoc_double(&point, "x", d->point.x);
	add_assoc_double(&point, "y", d->point.y);
	slot_set_array(Z_OBJ_P(rv), 0, &header);
	slot_set_array(Z_OBJ_P(rv), 1, &point);
}

/* Copies a native path's fields into the object's properties. */
static void path_props(zend_object *obj, const cairo_path_t *path)
{
	zval data;

	array_init_size(&data, path->num_data > 0 ? (uint32_t) path->num_data : 0);
	if (path->data != NULL) {
		for (int i = 0; i < path->num_data; i++) {
			zval el;

			path_data_new(&el, &path->data[i]);
			add_next_index_zval(&data, &el);
		}
	}
	slot_set_long(obj, 0, path->status);
	slot_set_array(obj, 1, &data);
	slot_set_long(obj, 2, path->num_data);
}

void phpcairo_path_new(zval *rv, cairo_path_t *path, bool owned)
{
	phpcairo_handle *intern;

	object_init_ex(rv, phpcairo_ce_cairo_path_t);
	intern = phpcairo_handle_from(Z_OBJ_P(rv));
	intern->ptr = path;
	intern->owned = owned && path != NULL;
	if (path != NULL) {
		path_props(Z_OBJ_P(rv), path);
	}
}

void phpcairo_record(zval *rv, void *ptr, zend_class_entry *ce, bool owned)
{
	phpcairo_handle *intern;

	object_init_ex(rv, ce);
	intern = phpcairo_handle_from(Z_OBJ_P(rv));
	intern->ptr = ptr;
	intern->owned = owned && ptr != NULL;
	if (ce == phpcairo_ce_cairo_rectangle_list_t && ptr != NULL) {
		cairo_rectangle_list_t *list = ptr;
		zval rects;

		array_init_size(&rects, list->num_rectangles > 0 ? (uint32_t) list->num_rectangles : 0);
		if (list->rectangles != NULL) {
			for (int i = 0; i < list->num_rectangles; i++) {
				zval el;

				phpcairo_rectangle_new(&el, &list->rectangles[i]);
				add_next_index_zval(&rects, &el);
			}
		}
		slot_set_long(Z_OBJ_P(rv), 0, list->status);
		slot_set_array(Z_OBJ_P(rv), 1, &rects);
		slot_set_long(Z_OBJ_P(rv), 2, list->num_rectangles);
	}
}

/* The 16 bytes of one element as cairo will read it: a header at a header position, a point elsewhere. */
static bool path_data_in(zval *el, bool header, cairo_path_data_t *out, uint32_t n)
{
	zend_object *o = list_struct(el, phpcairo_ce_cairo_path_data_t, 2, n);
	zval *view, *v;

	if (o == NULL) {
		return false;
	}
	view = slot(o, header ? 0 : 1);
	if (view == NULL) {
		return false;
	}
	if (Z_TYPE_P(view) != IS_ARRAY) {
		return true;
	}
	if (header) {
		v = zend_hash_str_find_deref(Z_ARRVAL_P(view), ZEND_STRL("type"));
		out->header.type = v != NULL ? (cairo_path_data_type_t) zval_get_long(v) : 0;
		v = zend_hash_str_find_deref(Z_ARRVAL_P(view), ZEND_STRL("length"));
		out->header.length = v != NULL ? (int) zval_get_long(v) : 0;
	} else {
		v = zend_hash_str_find_deref(Z_ARRVAL_P(view), ZEND_STRL("x"));
		out->point.x = v != NULL ? zval_get_double(v) : 0.0;
		v = zend_hash_str_find_deref(Z_ARRVAL_P(view), ZEND_STRL("y"));
		out->point.y = v != NULL ? zval_get_double(v) : 0.0;
	}
	return true;
}

/* cairo_path_t::__construct: a native path allocated as cairo allocates one, num_data elements zero past the list. */
ZEND_METHOD(cairo_path_t, __construct)
{
	zend_long status = 0, num_data = 0;
	HashTable *data = NULL;
	phpcairo_handle *intern = phpcairo_handle_from(Z_OBJ_P(ZEND_THIS));
	cairo_path_t *path;
	zval *el;
	int n = 0;
	int next_header = 0;

	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(status)
		Z_PARAM_ARRAY_HT(data)
		Z_PARAM_LONG(num_data)
	ZEND_PARSE_PARAMETERS_END();

	/* The C allocator, as cairo's: cairo_path_destroy() free()s both. */
	path = calloc(1, sizeof(cairo_path_t));
	if (path == NULL) {
		zend_throw_error(NULL, "cairo_path_t::__construct(): out of memory");
		RETURN_THROWS();
	}
	path->status = (cairo_status_t) status;
	path->num_data = (int) num_data;
	if (path->num_data > 0) {
		/* Three zero elements past the last: _cairo_path_append_to_context() reads a curve's three points
		 * after the header that starts it, wherever that header sits (cairo-path.c:436-460). */
		path->data = calloc((size_t) path->num_data + 3, sizeof(cairo_path_data_t));
		if (path->data == NULL) {
			free(path);
			zend_throw_error(NULL, "cairo_path_t::__construct(): out of memory for %d elements", (int) num_data);
			RETURN_THROWS();
		}
		if (data != NULL) {
			ZEND_HASH_FOREACH_VAL(data, el) {
				bool header;

				if (n >= path->num_data) {
					break;
				}
				header = n == next_header;
				if (!path_data_in(el, header, &path->data[n], (uint32_t) n)) {
					free(path->data);
					free(path);
					RETURN_THROWS();
				}
				if (header) {
					next_header = path->data[n].header.length >= 1 ? n + path->data[n].header.length : path->num_data;
				}
				n++;
			} ZEND_HASH_FOREACH_END();
		}
	}
	if (intern->ptr != NULL && intern->owned) {
		cairo_path_destroy(intern->ptr);
	}
	intern->ptr = path;
	intern->owned = true;
	path_props(Z_OBJ_P(ZEND_THIS), path);
}

ZEND_METHOD(cairo_path_t, pointer)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_LONG((zend_long) (uintptr_t) phpcairo_ptr(ZEND_THIS));
}

ZEND_METHOD(cairo_path_t, fromPointer)
{
	zend_long p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(p)
	ZEND_PARSE_PARAMETERS_END();
	phpcairo_path_new(return_value, (cairo_path_t *) (uintptr_t) p, false);
}

ZEND_METHOD(cairo_rectangle_list_t, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(cairo_rectangle_list_t, pointer)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_LONG((zend_long) (uintptr_t) phpcairo_ptr(ZEND_THIS));
}

ZEND_METHOD(cairo_font_options_t, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(cairo_font_options_t, pointer)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_LONG((zend_long) (uintptr_t) phpcairo_ptr(ZEND_THIS));
}

ZEND_METHOD(cairo_font_options_t, fromPointer)
{
	zend_long p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(p)
	ZEND_PARSE_PARAMETERS_END();
	phpcairo_record(return_value, (void *) (uintptr_t) p, phpcairo_ce_cairo_font_options_t, false);
}

PHPCAIRO_HANDLE_METHODS(cairo_t)
PHPCAIRO_HANDLE_METHODS(cairo_surface_t)
PHPCAIRO_HANDLE_METHODS(cairo_device_t)
PHPCAIRO_HANDLE_METHODS(cairo_pattern_t)
PHPCAIRO_HANDLE_METHODS(cairo_font_face_t)
PHPCAIRO_HANDLE_METHODS(cairo_scaled_font_t)
PHPCAIRO_HANDLE_METHODS(cairo_region_t)

/* Struct constructors: every field, in field order. */
ZEND_METHOD(cairo_path_data_t, __construct)
{
	HashTable *header = NULL, *point = NULL;
	zval h, p;

	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ARRAY_HT(header)
		Z_PARAM_ARRAY_HT(point)
	ZEND_PARSE_PARAMETERS_END();
	/* The declared defaults: gen_stub declares an array property default only when empty. */
	if (header != NULL) {
		ZVAL_ARR(&h, zend_array_dup(header));
	} else {
		array_init_size(&h, 2);
		add_assoc_long(&h, "type", 0);
		add_assoc_long(&h, "length", 0);
	}
	slot_set_array(Z_OBJ_P(ZEND_THIS), 0, &h);
	if (point != NULL) {
		ZVAL_ARR(&p, zend_array_dup(point));
	} else {
		array_init_size(&p, 2);
		add_assoc_double(&p, "x", 0.0);
		add_assoc_double(&p, "y", 0.0);
	}
	slot_set_array(Z_OBJ_P(ZEND_THIS), 1, &p);
}

ZEND_METHOD(cairo_matrix_t, __construct)
{
	double v[6] = {0, 0, 0, 0, 0, 0};

	ZEND_PARSE_PARAMETERS_START(0, 6)
		Z_PARAM_OPTIONAL
		Z_PARAM_DOUBLE(v[0])
		Z_PARAM_DOUBLE(v[1])
		Z_PARAM_DOUBLE(v[2])
		Z_PARAM_DOUBLE(v[3])
		Z_PARAM_DOUBLE(v[4])
		Z_PARAM_DOUBLE(v[5])
	ZEND_PARSE_PARAMETERS_END();
	for (uint32_t i = 0; i < 6; i++) {
		slot_set_double(Z_OBJ_P(ZEND_THIS), i, v[i]);
	}
}

ZEND_METHOD(cairo_user_data_key_t, __construct)
{
	zend_long unused = 0;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(unused)
	ZEND_PARSE_PARAMETERS_END();
	slot_set_long(Z_OBJ_P(ZEND_THIS), 0, unused);
}

ZEND_METHOD(cairo_rectangle_int_t, __construct)
{
	zend_long v[4] = {0, 0, 0, 0};

	ZEND_PARSE_PARAMETERS_START(0, 4)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(v[0])
		Z_PARAM_LONG(v[1])
		Z_PARAM_LONG(v[2])
		Z_PARAM_LONG(v[3])
	ZEND_PARSE_PARAMETERS_END();
	for (uint32_t i = 0; i < 4; i++) {
		slot_set_long(Z_OBJ_P(ZEND_THIS), i, v[i]);
	}
}

ZEND_METHOD(cairo_rectangle_t, __construct)
{
	double v[4] = {0, 0, 0, 0};

	ZEND_PARSE_PARAMETERS_START(0, 4)
		Z_PARAM_OPTIONAL
		Z_PARAM_DOUBLE(v[0])
		Z_PARAM_DOUBLE(v[1])
		Z_PARAM_DOUBLE(v[2])
		Z_PARAM_DOUBLE(v[3])
	ZEND_PARSE_PARAMETERS_END();
	for (uint32_t i = 0; i < 4; i++) {
		slot_set_double(Z_OBJ_P(ZEND_THIS), i, v[i]);
	}
}

ZEND_METHOD(cairo_glyph_t, __construct)
{
	zend_long index = 0;
	double x = 0, y = 0;

	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(index)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();
	slot_set_long(Z_OBJ_P(ZEND_THIS), 0, index);
	slot_set_double(Z_OBJ_P(ZEND_THIS), 1, x);
	slot_set_double(Z_OBJ_P(ZEND_THIS), 2, y);
}

ZEND_METHOD(cairo_text_cluster_t, __construct)
{
	zend_long bytes = 0, glyphs = 0;

	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(bytes)
		Z_PARAM_LONG(glyphs)
	ZEND_PARSE_PARAMETERS_END();
	slot_set_long(Z_OBJ_P(ZEND_THIS), 0, bytes);
	slot_set_long(Z_OBJ_P(ZEND_THIS), 1, glyphs);
}

ZEND_METHOD(cairo_text_extents_t, __construct)
{
	double v[6] = {0, 0, 0, 0, 0, 0};

	ZEND_PARSE_PARAMETERS_START(0, 6)
		Z_PARAM_OPTIONAL
		Z_PARAM_DOUBLE(v[0])
		Z_PARAM_DOUBLE(v[1])
		Z_PARAM_DOUBLE(v[2])
		Z_PARAM_DOUBLE(v[3])
		Z_PARAM_DOUBLE(v[4])
		Z_PARAM_DOUBLE(v[5])
	ZEND_PARSE_PARAMETERS_END();
	for (uint32_t i = 0; i < 6; i++) {
		slot_set_double(Z_OBJ_P(ZEND_THIS), i, v[i]);
	}
}

ZEND_METHOD(cairo_font_extents_t, __construct)
{
	double v[5] = {0, 0, 0, 0, 0};

	ZEND_PARSE_PARAMETERS_START(0, 5)
		Z_PARAM_OPTIONAL
		Z_PARAM_DOUBLE(v[0])
		Z_PARAM_DOUBLE(v[1])
		Z_PARAM_DOUBLE(v[2])
		Z_PARAM_DOUBLE(v[3])
		Z_PARAM_DOUBLE(v[4])
	ZEND_PARSE_PARAMETERS_END();
	for (uint32_t i = 0; i < 5; i++) {
		slot_set_double(Z_OBJ_P(ZEND_THIS), i, v[i]);
	}
}

/* ---- user data ---------------------------------------------------------------------------------------------- */

/* A user-data record: { value, destroy callable, key object }. The key object is held so its address, which is the
 * key, is not reused while the data is set. */
static void user_data_destroy(void *p)
{
	phpcairo_rec *rec = p;
	zval rv;

	if (phpcairo_call(rec, &rec->v[1], &rv, 1, &rec->v[0])) {
		zval_ptr_dtor(&rv);
	}
	phpcairo_rec_free(rec);
}

const cairo_user_data_key_t *phpcairo_user_data_key(zval *key)
{
	return (const cairo_user_data_key_t *) Z_OBJ_P(key);
}

phpcairo_rec *phpcairo_user_data_rec(zval *key, zval *user_data, zend_fcall_info *destroy)
{
	phpcairo_rec *rec;

	if (Z_TYPE_P(user_data) == IS_NULL) {
		return NULL;
	}
	rec = phpcairo_rec_new();
	ZVAL_COPY(&rec->v[0], user_data);
	if (ZEND_FCI_INITIALIZED(*destroy)) {
		ZVAL_COPY(&rec->v[1], &destroy->function_name);
	}
	ZVAL_COPY(&rec->v[2], key);
	return rec;
}

cairo_destroy_func_t phpcairo_user_data_destroy(phpcairo_rec *rec)
{
	return rec != NULL ? user_data_destroy : NULL;
}

zend_long phpcairo_user_data_status(cairo_status_t status, phpcairo_rec *rec)
{
	if (status != CAIRO_STATUS_SUCCESS && rec != NULL) {
		phpcairo_rec_free(rec);
	}
	return status;
}

void phpcairo_user_data_value(zval *rv, void *data)
{
	phpcairo_rec *rec = data;

	if (rec == NULL || !phpcairo_rec_here(rec)) {
		ZVAL_NULL(rv);
		return;
	}
	ZVAL_COPY(rv, &rec->v[0]);
}

/* ---- streams ------------------------------------------------------------------------------------------------- */

cairo_status_t phpcairo_write_trampoline(void *closure, const unsigned char *data, unsigned int length)
{
	phpcairo_rec *rec = closure;
	zval args[3], rv;
	cairo_status_t status = CAIRO_STATUS_WRITE_ERROR;

	if (!phpcairo_rec_here(rec)) {
		return CAIRO_STATUS_WRITE_ERROR;
	}
	ZVAL_COPY(&args[0], &rec->v[1]);
	ZVAL_STRINGL(&args[1], (const char *) data, length);
	ZVAL_LONG(&args[2], length);
	if (phpcairo_call(rec, &rec->v[0], &rv, 3, args)) {
		status = (cairo_status_t) zval_get_long(&rv);
		zval_ptr_dtor(&rv);
	}
	zval_ptr_dtor(&args[0]);
	zval_ptr_dtor(&args[1]);
	return status;
}

cairo_status_t phpcairo_read_trampoline(void *closure, unsigned char *data, unsigned int length)
{
	phpcairo_rec *rec = closure;
	zval args[3], rv, *got;
	cairo_status_t status = CAIRO_STATUS_READ_ERROR;

	memset(data, 0, length);
	if (!phpcairo_rec_here(rec)) {
		return CAIRO_STATUS_READ_ERROR;
	}
	ZVAL_COPY(&args[0], &rec->v[1]);
	ZVAL_NEW_REF(&args[1], &EG(uninitialized_zval));
	ZVAL_LONG(&args[2], length);
	if (phpcairo_call(rec, &rec->v[0], &rv, 3, args)) {
		status = (cairo_status_t) zval_get_long(&rv);
		zval_ptr_dtor(&rv);
		got = Z_REFVAL(args[1]);
		if (Z_TYPE_P(got) == IS_STRING) {
			memcpy(data, Z_STRVAL_P(got), MIN(Z_STRLEN_P(got), length));
		}
	}
	zval_ptr_dtor(&args[0]);
	zval_ptr_dtor(&args[1]);
	return status;
}

phpcairo_rec *phpcairo_stream_rec(zval *callable, zval *closure)
{
	phpcairo_rec *rec = phpcairo_rec_new();

	ZVAL_COPY(&rec->v[0], callable);
	ZVAL_COPY(&rec->v[1], closure);
	return rec;
}

/* The record lives as user data of the object, under its own address as the key: freed with the object. A nil
 * object keeps no user data, so the record is freed now. */
void phpcairo_surface_keep(cairo_surface_t *surface, phpcairo_rec *rec)
{
	if (cairo_surface_set_user_data(surface, (const cairo_user_data_key_t *) rec, rec, phpcairo_rec_free) != CAIRO_STATUS_SUCCESS) {
		phpcairo_rec_free(rec);
	}
}

void phpcairo_device_keep(cairo_device_t *device, phpcairo_rec *rec)
{
	if (device == NULL || cairo_device_set_user_data(device, (const cairo_user_data_key_t *) rec, rec, phpcairo_rec_free) != CAIRO_STATUS_SUCCESS) {
		phpcairo_rec_free(rec);
	}
}

/* ---- registration -------------------------------------------------------------------------------------------- */

#include "../stubs/cairo_types_arginfo.h"

void phpcairo_register_types(int module_number)
{
	phpcairo_handles_init();
	register_cairo_types_symbols(module_number);

	phpcairo_ce_cairo_t = register_class_cairo_t();
	phpcairo_ce_cairo_surface_t = register_class_cairo_surface_t();
	phpcairo_ce_cairo_device_t = register_class_cairo_device_t();
	phpcairo_ce_cairo_pattern_t = register_class_cairo_pattern_t();
	phpcairo_ce_cairo_font_face_t = register_class_cairo_font_face_t();
	phpcairo_ce_cairo_scaled_font_t = register_class_cairo_scaled_font_t();
	phpcairo_ce_cairo_region_t = register_class_cairo_region_t();
	phpcairo_ce_cairo_font_options_t = register_class_cairo_font_options_t();
	phpcairo_ce_cairo_path_t = register_class_cairo_path_t();
	phpcairo_ce_cairo_rectangle_list_t = register_class_cairo_rectangle_list_t();
	phpcairo_handle_setup(phpcairo_ce_cairo_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_surface_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_device_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_pattern_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_font_face_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_scaled_font_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_region_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_font_options_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_path_t);
	phpcairo_handle_setup(phpcairo_ce_cairo_rectangle_list_t);
	phpcairo_ce_cairo_path_t->default_object_handlers = &phpcairo_record_handlers;
	phpcairo_ce_cairo_rectangle_list_t->default_object_handlers = &phpcairo_record_handlers;

	phpcairo_ce_cairo_path_data_t = register_class_cairo_path_data_t();
	phpcairo_ce_cairo_matrix_t = register_class_cairo_matrix_t();
	phpcairo_ce_cairo_user_data_key_t = register_class_cairo_user_data_key_t();
	phpcairo_ce_cairo_rectangle_int_t = register_class_cairo_rectangle_int_t();
	phpcairo_ce_cairo_rectangle_t = register_class_cairo_rectangle_t();
	phpcairo_ce_cairo_glyph_t = register_class_cairo_glyph_t();
	phpcairo_ce_cairo_text_cluster_t = register_class_cairo_text_cluster_t();
	phpcairo_ce_cairo_text_extents_t = register_class_cairo_text_extents_t();
	phpcairo_ce_cairo_font_extents_t = register_class_cairo_font_extents_t();
	phpcairo_struct_setup(phpcairo_ce_cairo_path_data_t);
	phpcairo_struct_setup(phpcairo_ce_cairo_matrix_t);
	phpcairo_struct_setup(phpcairo_ce_cairo_user_data_key_t);
	phpcairo_struct_setup(phpcairo_ce_cairo_rectangle_int_t);
	phpcairo_struct_setup(phpcairo_ce_cairo_rectangle_t);
	phpcairo_struct_setup(phpcairo_ce_cairo_glyph_t);
	phpcairo_struct_setup(phpcairo_ce_cairo_text_cluster_t);
	phpcairo_struct_setup(phpcairo_ce_cairo_text_extents_t);
	phpcairo_struct_setup(phpcairo_ce_cairo_font_extents_t);
}

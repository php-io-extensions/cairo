#ifndef PHPCAIRO_RUNTIME_H
#define PHPCAIRO_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_cairo.h"
#include "cairo.h"

/*
 * A record of PHP values cairo keeps for the binding: the callables and data of a callback, a user-data value
 * and its destroy callable, the string behind mime data. cairo holds the record as its closure or user data and
 * frees it through phpcairo_rec_free(), on whatever thread drops the object's last reference.
 *
 * The values belong to the PHP thread that made the record (its owner). Only the owner calls them or releases
 * them: a record cairo frees on another thread is handed to its owner, which releases its values the next time it
 * makes a record or at request end. At request end the owner releases the values of every record it still has
 * and marks the records dead; cairo frees a dead record without touching PHP.
 */
#define PHPCAIRO_REC_VALUES 6

typedef struct phpcairo_rec {
	struct phpcairo_rec *prev, *next; /* the owner's list of live records, or its list of records handed back */
	void *owner;                      /* the owner thread's module globals; NULL once the record is dead */
	zval v[PHPCAIRO_REC_VALUES];      /* undef where unused */
	unsigned char *bytes;             /* mime data cairo reads: a malloc()ed copy, freed with the record */
} phpcairo_rec;

ZEND_BEGIN_MODULE_GLOBALS(cairo)
	phpcairo_rec *live;               /* this thread's live records */
	phpcairo_rec *pending;            /* records other threads freed, whose values this thread releases */
ZEND_END_MODULE_GLOBALS(cairo)

ZEND_EXTERN_MODULE_GLOBALS(cairo)
#define PHPCAIRO_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(cairo, v)

/* A new record owned by this thread, its values undef. */
phpcairo_rec *phpcairo_rec_new(void);
/* rec->bytes = a copy of length bytes of data, zero past the string; false when malloc() failed. The copy lives as
 * long as the record, past request end, as long as cairo holds it. */
bool phpcairo_rec_bytes(phpcairo_rec *rec, zend_string *data, unsigned long length);
/* A new dead record: no owner, its values undef. For a copy cairo makes of a record no PHP thread can use. */
phpcairo_rec *phpcairo_rec_dead(void);
/* Whether this thread owns the record and it is alive: only then may its values be read, called or replaced. */
bool phpcairo_rec_here(phpcairo_rec *rec);
/* cairo is done with the record (a cairo_destroy_func_t). */
void phpcairo_rec_free(void *rec);
/* Request end: every record of this thread dead, its values and the records handed back to it released. */
void phpcairo_rec_shutdown(void);
void phpcairo_rec_lock_init(void);
void phpcairo_rec_lock_destroy(void);

/*
 * Locks PHP holds on a cairo object: cairo_device_acquire() on a device, cairo_ft_scaled_font_lock_face() on the FT_Face
 * cairo's unscaled font owns. Counted per key (the device, the FT_Face), process-wide: cairo's own locks are balanced
 * inside each call, so between calls the count is cairo's. While a key's count is above 0 the binding holds one
 * reference on the object (the device, the scaled font of the first lock), so the device or unscaled font cannot be
 * destroyed while locked and the key cannot be reused.
 */
typedef enum {
	PHPCAIRO_HELD_DEVICE,
	PHPCAIRO_HELD_FT_FACE,
} phpcairo_held_kind;

void phpcairo_held_init(void);
/* Frees the counts at module shutdown; the references they hold stay with cairo, which is never torn down. */
void phpcairo_held_destroy(void);
/* One lock on key taken; obj (the device, or the scaled font locked) is referenced when the key had none. */
void phpcairo_held_add(phpcairo_held_kind kind, void *key, void *obj);
/* The number of locks held on key. */
zend_long phpcairo_held_count(void *key);
/*
 * One lock on key given back. Returns the reference to drop once cairo has unlocked (the last lock), or NULL; *kind
 * says how to drop it.
 */
void *phpcairo_held_take(void *key, phpcairo_held_kind *kind);
/* Drops a reference phpcairo_held_take() returned. */
void phpcairo_held_drop(phpcairo_held_kind kind, void *obj);

/*
 * Calls a PHP callable from a cairo callback on the record's owner thread: false, with rv undef, when the record
 * is not here (another thread, or dead) or an exception is pending. The callable and arguments are held for the
 * call, so the record may go while it runs.
 */
bool phpcairo_call(phpcairo_rec *rec, zval *callable, zval *rv, uint32_t argc, zval *argv);

/* Handles. */
typedef struct {
	void *ptr;    /* the native object; NULL after its *_destroy() or from fromPointer(0) */
	bool owned;   /* cairo_font_options_t, cairo_path_t, cairo_rectangle_list_t: dropping the object frees ptr */
	zend_object std;
} phpcairo_handle;

static zend_always_inline phpcairo_handle *phpcairo_handle_from(zend_object *obj)
{
	return (phpcairo_handle *) ((char *) obj - XtOffsetOf(phpcairo_handle, std));
}

extern zend_class_entry *phpcairo_ce_cairo_t;
extern zend_class_entry *phpcairo_ce_cairo_surface_t;
extern zend_class_entry *phpcairo_ce_cairo_device_t;
extern zend_class_entry *phpcairo_ce_cairo_pattern_t;
extern zend_class_entry *phpcairo_ce_cairo_font_face_t;
extern zend_class_entry *phpcairo_ce_cairo_scaled_font_t;
extern zend_class_entry *phpcairo_ce_cairo_region_t;
extern zend_class_entry *phpcairo_ce_cairo_font_options_t;
extern zend_class_entry *phpcairo_ce_cairo_path_t;
extern zend_class_entry *phpcairo_ce_cairo_rectangle_list_t;

extern zend_class_entry *phpcairo_ce_cairo_path_data_t;
extern zend_class_entry *phpcairo_ce_cairo_matrix_t;
extern zend_class_entry *phpcairo_ce_cairo_user_data_key_t;
extern zend_class_entry *phpcairo_ce_cairo_rectangle_int_t;
extern zend_class_entry *phpcairo_ce_cairo_rectangle_t;
extern zend_class_entry *phpcairo_ce_cairo_glyph_t;
extern zend_class_entry *phpcairo_ce_cairo_text_cluster_t;
extern zend_class_entry *phpcairo_ce_cairo_text_extents_t;
extern zend_class_entry *phpcairo_ce_cairo_font_extents_t;

/* rv = a new handle of class ce holding ptr and the reference the caller hands over; NULL gives null. */
void phpcairo_adopt(zval *rv, void *ptr, zend_class_entry *ce);
/* rv = a new handle of class ce holding ptr with a reference of its own (the *_reference call); NULL gives null. */
void phpcairo_borrow(zval *rv, void *ptr, zend_class_entry *ce);
/* rv = a handle on a cairo_font_options_t, cairo_path_t or cairo_rectangle_list_t, owning it or not. */
void phpcairo_record(zval *rv, void *ptr, zend_class_entry *ce, bool owned);
/* rv = a handle for a PHP callback: it holds ptr without a reference (cairo may hand an object whose count is 0,
 * a copy being made or a pattern being finished). phpcairo_unscope() clears it and drops it when the callback
 * returns; a PHP value that kept it then holds NULL. */
void phpcairo_scoped(zval *rv, void *ptr, zend_class_entry *ce);
void phpcairo_unscope(zval *rv);
/* The native pointer a handle holds, NULL included. */
void *phpcairo_ptr(zval *zv);
/* The native pointer of handle parameter arg_num for a cairo call that dereferences it: NULL, with a ValueError,
 * when the handle holds NULL. */
void *phpcairo_live(zval *zv, uint32_t arg_num);
/* The *_destroy() call of a handle's class: a refcounted handle drops the reference it holds (a scoped handle
 * holds none); cairo_font_options_t, cairo_path_t and cairo_rectangle_list_t free the native object, as C's
 * call does. cairo checks NULL itself. The handle then holds NULL. */
void phpcairo_destroy(zval *zv);
/* The handle no longer holds its pointer, without a call: cairo consumed the reference (cairo_surface_unmap_image). */
void phpcairo_forget(zval *zv);

/* Struct copies. *_in reads the object and answers false with the engine's error pending when a property was
 * unset(); *_out writes every field; *_new makes a new object. */
bool phpcairo_matrix_in(zval *obj, cairo_matrix_t *out);
void phpcairo_matrix_out(zval *obj, const cairo_matrix_t *in);
bool phpcairo_rectangle_int_in(zval *obj, cairo_rectangle_int_t *out);
void phpcairo_rectangle_int_out(zval *obj, const cairo_rectangle_int_t *in);
void phpcairo_rectangle_int_new(zval *rv, const cairo_rectangle_int_t *in);
bool phpcairo_rectangle_in(zval *obj, cairo_rectangle_t *out);
void phpcairo_rectangle_out(zval *obj, const cairo_rectangle_t *in);
void phpcairo_rectangle_new(zval *rv, const cairo_rectangle_t *in);
bool phpcairo_text_extents_in(zval *obj, cairo_text_extents_t *out);
void phpcairo_text_extents_out(zval *obj, const cairo_text_extents_t *in);
void phpcairo_text_extents_new(zval *rv, const cairo_text_extents_t *in);
bool phpcairo_font_extents_in(zval *obj, cairo_font_extents_t *out);
void phpcairo_font_extents_out(zval *obj, const cairo_font_extents_t *in);
void phpcairo_font_extents_new(zval *rv, const cairo_font_extents_t *in);

/*
 * Lists cairo reads: array|int parameters. An int is the address of the native array, used as it is. A list is
 * copied into a new array of max(count, 0) elements (count: the int the C call gets), zero past the list; an element that is not an object of the
 * struct class is a TypeError. *owned tells the caller to efree() the copy. false with an exception pending.
 */
bool phpcairo_glyphs_in(zval *arg, int count, uint32_t arg_num, cairo_glyph_t **out, bool *owned);
bool phpcairo_clusters_in(zval *arg, int count, uint32_t arg_num, cairo_text_cluster_t **out, bool *owned);
bool phpcairo_rectangles_int_in(zval *arg, int count, uint32_t arg_num, cairo_rectangle_int_t **out, bool *owned);
/* A list of max(count, 0) doubles, zero past the list (emalloc'd, NULL when the count is 0 or less). */
double *phpcairo_doubles_in(HashTable *list, int count);
/* length bytes of a string cairo reads with its length: negative or up to the string's own length is the string
 * itself; longer is a zero-padded copy in *pad (efree it). */
const char *phpcairo_bytes_in(zend_string *s, int length, char **pad);

/* By-reference outputs. */
void phpcairo_set_double(zval *ref, double value);
void phpcairo_set_long(zval *ref, zend_long value);
double phpcairo_get_double(zval *ref);
zend_long phpcairo_get_long(zval *ref);

/* cairo_path_t: a new object over a native path, owned or not, its properties copied from the path. */
void phpcairo_path_new(zval *rv, cairo_path_t *path, bool owned);

/*
 * User data: the key is the cairo_user_data_key_t object's address. The record { value, destroy callable, key
 * object } holds the key object so its address is not reused while the data is set. A null value is C's NULL
 * (no record), which removes the data.
 */
const cairo_user_data_key_t *phpcairo_user_data_key(zval *key);
phpcairo_rec *phpcairo_user_data_rec(zval *key, zval *user_data, zend_fcall_info *destroy);
cairo_destroy_func_t phpcairo_user_data_destroy(phpcairo_rec *rec);
/* The status of the *_set_user_data() call; the record is freed when cairo did not take it. */
zend_long phpcairo_user_data_status(cairo_status_t status, phpcairo_rec *rec);
/* rv = the value of the record a *_get_user_data() call returned, or null. */
void phpcairo_user_data_value(zval *rv, void *data);

/* cairo_write_func_t and cairo_read_func_t over a PHP callable and closure: { callable, closure } in a record. */
cairo_status_t phpcairo_write_trampoline(void *closure, const unsigned char *data, unsigned int length);
cairo_status_t phpcairo_read_trampoline(void *closure, unsigned char *data, unsigned int length);
/* A record { callable, closure } for a write or read function cairo calls during one call only. */
phpcairo_rec *phpcairo_stream_rec(zval *callable, zval *closure);
/* A record a surface or device keeps, freed with the object: user data under the record's own address. */
void phpcairo_surface_keep(cairo_surface_t *surface, phpcairo_rec *rec);
void phpcairo_device_keep(cairo_device_t *device, phpcairo_rec *rec);

#ifdef PHPCAIRO_PROBES
bool phpcairo_probe_off(const char *id);
# define PHPCAIRO_PROBE_OFF(id) phpcairo_probe_off(id)
#else
# define PHPCAIRO_PROBE_OFF(id) 0
#endif

/* __construct (private, empty), pointer() and fromPointer() of a refcounted handle class. */
#define PHPCAIRO_HANDLE_METHODS(cls) \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); } \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) phpcairo_ptr(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		zend_class_entry *scope = zend_get_called_scope(execute_data); \
		if (p == 0) { object_init_ex(return_value, scope); return; } \
		phpcairo_borrow(return_value, (void *) (uintptr_t) p, scope); }

void phpcairo_register_version(int module_number);
void phpcairo_register_types(int module_number);
void phpcairo_register_context(int module_number);
void phpcairo_register_text(int module_number);
void phpcairo_register_surface(int module_number);
void phpcairo_register_pattern(int module_number);
void phpcairo_register_matrix(int module_number);
void phpcairo_register_region(int module_number);
void phpcairo_register_pdf(int module_number);
void phpcairo_register_ps(int module_number);
void phpcairo_register_svg(int module_number);
void phpcairo_register_script(int module_number);
void phpcairo_register_tee(int module_number);
void phpcairo_register_ft(int module_number);

#endif

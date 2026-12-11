/* cairo.h: surfaces, image and recording surfaces, observers, devices, PNG and mime data. */

#include "runtime.h"
#include "../stubs/cairo_surface_arginfo.h"

ZEND_FUNCTION(cairo_surface_destroy)
{
	zval *z_surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_surface);
}

ZEND_FUNCTION(cairo_device_destroy)
{
	zval *z_device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_device);
}

ZEND_FUNCTION(cairo_surface_set_user_data)
{
	zval *z_surface, *key, *user_data;
	zend_fcall_info destroy = empty_fcall_info;
	zend_fcall_info_cache destroy_cache = empty_fcall_info_cache;
	cairo_surface_t *surface;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
		Z_PARAM_ZVAL(user_data)
		Z_PARAM_FUNC_OR_NULL(destroy, destroy_cache)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_user_data_rec(key, user_data, &destroy);
	RETURN_LONG(phpcairo_user_data_status(cairo_surface_set_user_data(surface, phpcairo_user_data_key(key), rec, phpcairo_user_data_destroy(rec)), rec));
}

ZEND_FUNCTION(cairo_surface_get_user_data)
{
	zval *z_surface, *key;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_user_data_value(return_value, cairo_surface_get_user_data(surface, phpcairo_user_data_key(key)));
}

ZEND_FUNCTION(cairo_device_set_user_data)
{
	zval *z_device, *key, *user_data;
	zend_fcall_info destroy = empty_fcall_info;
	zend_fcall_info_cache destroy_cache = empty_fcall_info_cache;
	cairo_device_t *device;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
		Z_PARAM_ZVAL(user_data)
		Z_PARAM_FUNC_OR_NULL(destroy, destroy_cache)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_live(z_device, 1);
	if (device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_user_data_rec(key, user_data, &destroy);
	RETURN_LONG(phpcairo_user_data_status(cairo_device_set_user_data(device, phpcairo_user_data_key(key), rec, phpcairo_user_data_destroy(rec)), rec));
}

ZEND_FUNCTION(cairo_device_get_user_data)
{
	zval *z_device, *key;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_live(z_device, 1);
	if (device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_user_data_value(return_value, cairo_device_get_user_data(device, phpcairo_user_data_key(key)));
}

/* cairo_surface_observer_callback_t: the record { callable, data } is user data of the observer surface. */
static void observer_callback(cairo_surface_t *observer, cairo_surface_t *target, void *data)
{
	phpcairo_rec *rec = data;
	zval args[3], rv;

	if (!phpcairo_rec_here(rec)) {
		return;
	}
	phpcairo_scoped(&args[0], observer, phpcairo_ce_cairo_surface_t);
	phpcairo_scoped(&args[1], target, phpcairo_ce_cairo_surface_t);
	ZVAL_COPY(&args[2], &rec->v[1]);
	if (phpcairo_call(rec, &rec->v[0], &rv, 3, args)) {
		zval_ptr_dtor(&rv);
	}
	phpcairo_unscope(&args[0]);
	phpcairo_unscope(&args[1]);
	zval_ptr_dtor(&args[2]);
}

typedef cairo_status_t (*observer_add_fn)(cairo_surface_t *, cairo_surface_observer_callback_t, void *);

/* The status of an add call: the record stays with the surface when cairo took the callback. */
static zend_long observer_add(cairo_surface_t *surface, observer_add_fn add, zend_fcall_info *func, zval *data)
{
	phpcairo_rec *rec = phpcairo_rec_new();
	cairo_status_t status;

	ZVAL_COPY(&rec->v[0], &func->function_name);
	ZVAL_COPY(&rec->v[1], data);
	status = add(surface, observer_callback, rec);
	if (status == CAIRO_STATUS_SUCCESS) {
		phpcairo_surface_keep(surface, rec);
	} else {
		phpcairo_rec_free(rec);
	}
	return status;
}

ZEND_FUNCTION(cairo_surface_observer_add_paint_callback)
{
	zval *z_surface, *data;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(data)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	RETURN_LONG(observer_add(surface, cairo_surface_observer_add_paint_callback, &fci, data));
}

ZEND_FUNCTION(cairo_surface_observer_add_mask_callback)
{
	zval *z_surface, *data;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(data)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	RETURN_LONG(observer_add(surface, cairo_surface_observer_add_mask_callback, &fci, data));
}

ZEND_FUNCTION(cairo_surface_observer_add_fill_callback)
{
	zval *z_surface, *data;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(data)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	RETURN_LONG(observer_add(surface, cairo_surface_observer_add_fill_callback, &fci, data));
}

ZEND_FUNCTION(cairo_surface_observer_add_stroke_callback)
{
	zval *z_surface, *data;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(data)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	RETURN_LONG(observer_add(surface, cairo_surface_observer_add_stroke_callback, &fci, data));
}

ZEND_FUNCTION(cairo_surface_observer_add_glyphs_callback)
{
	zval *z_surface, *data;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(data)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	RETURN_LONG(observer_add(surface, cairo_surface_observer_add_glyphs_callback, &fci, data));
}

ZEND_FUNCTION(cairo_surface_observer_add_flush_callback)
{
	zval *z_surface, *data;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(data)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	RETURN_LONG(observer_add(surface, cairo_surface_observer_add_flush_callback, &fci, data));
}

ZEND_FUNCTION(cairo_surface_observer_add_finish_callback)
{
	zval *z_surface, *data;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(data)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	RETURN_LONG(observer_add(surface, cairo_surface_observer_add_finish_callback, &fci, data));
}

ZEND_FUNCTION(cairo_surface_observer_print)
{
	zval *z_surface, *closure;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;
	phpcairo_rec *rec;
	cairo_status_t status;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(closure)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_stream_rec(&fci.function_name, closure);
	status = cairo_surface_observer_print(surface, phpcairo_write_trampoline, rec);
	phpcairo_rec_free(rec);
	RETURN_LONG(status);
}

ZEND_FUNCTION(cairo_device_observer_print)
{
	zval *z_device, *closure;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_device_t *device;
	phpcairo_rec *rec;
	cairo_status_t status;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(closure)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_live(z_device, 1);
	if (device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_stream_rec(&fci.function_name, closure);
	status = cairo_device_observer_print(device, phpcairo_write_trampoline, rec);
	phpcairo_rec_free(rec);
	RETURN_LONG(status);
}

ZEND_FUNCTION(cairo_surface_write_to_png_stream)
{
	zval *z_surface, *closure;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	cairo_surface_t *surface;
	phpcairo_rec *rec;
	cairo_status_t status;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(closure)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_stream_rec(&fci.function_name, closure);
	status = cairo_surface_write_to_png_stream(surface, phpcairo_write_trampoline, rec);
	phpcairo_rec_free(rec);
	RETURN_LONG(status);
}

ZEND_FUNCTION(cairo_image_surface_create_from_png_stream)
{
	zval *closure;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	phpcairo_rec *rec;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(closure)
	ZEND_PARSE_PARAMETERS_END();

	rec = phpcairo_stream_rec(&fci.function_name, closure);
	surface = cairo_image_surface_create_from_png_stream(phpcairo_read_trampoline, rec);
	phpcairo_rec_free(rec);
	phpcairo_adopt(return_value, surface, phpcairo_ce_cairo_surface_t);
}

/* cairo's destroy of mime data: the PHP destroy callable gets the closure, then the record and its bytes go. */
static void mime_data_destroy(void *data)
{
	phpcairo_rec *rec = data;
	zval rv;

	if (phpcairo_call(rec, &rec->v[0], &rv, 1, &rec->v[1])) {
		zval_ptr_dtor(&rv);
	}
	phpcairo_rec_free(rec);
}

ZEND_FUNCTION(cairo_surface_set_mime_data)
{
	zval *z_surface, *closure;
	zend_string *mime_type, *data = NULL;
	zend_long length;
	zend_fcall_info destroy = empty_fcall_info;
	zend_fcall_info_cache destroy_cache = empty_fcall_info_cache;
	cairo_surface_t *surface;
	phpcairo_rec *rec = NULL;
	cairo_status_t status;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_STR(mime_type)
		Z_PARAM_STR_OR_NULL(data)
		Z_PARAM_LONG(length)
		Z_PARAM_FUNC_OR_NULL(destroy, destroy_cache)
		Z_PARAM_ZVAL(closure)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* cairo keeps the pointer and reads (unsigned long) $length bytes when it emits the surface, which can be
	 * after request end: the record holds a copy that lives as long as cairo keeps it. */
	if (data != NULL) {
		rec = phpcairo_rec_new();
		if (!phpcairo_rec_bytes(rec, data, (unsigned long) length)) {
			phpcairo_rec_free(rec);
			zend_throw_error(NULL, "cairo_surface_set_mime_data(): out of memory copying %lu bytes", (unsigned long) length);
			RETURN_THROWS();
		}
		if (ZEND_FCI_INITIALIZED(destroy)) {
			ZVAL_COPY(&rec->v[0], &destroy.function_name);
		}
		ZVAL_COPY(&rec->v[1], closure);
	}
	status = cairo_surface_set_mime_data(surface, ZSTR_VAL(mime_type), rec != NULL ? rec->bytes : NULL, (unsigned long) length,
		rec != NULL ? mime_data_destroy : NULL, rec);
	if (status != CAIRO_STATUS_SUCCESS && rec != NULL) {
		phpcairo_rec_free(rec);
	}
	RETURN_LONG(status);
}

ZEND_FUNCTION(cairo_surface_get_mime_data)
{
	zval *z_surface, *z_data, *z_length;
	zend_string *mime_type;
	cairo_surface_t *surface;
	const unsigned char *data = NULL;
	unsigned long length = 0;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_STR(mime_type)
		Z_PARAM_ZVAL(z_data)
		Z_PARAM_ZVAL(z_length)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_get_mime_data(surface, ZSTR_VAL(mime_type), &data, &length);
	if (data != NULL) {
		ZEND_TRY_ASSIGN_REF_STRINGL(z_data, (const char *) data, length);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(z_data);
	}
	phpcairo_set_long(z_length, (zend_long) length);
}

ZEND_FUNCTION(cairo_image_surface_create_for_data)
{
	zend_long data, format, width, height, stride;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_LONG(data)
		Z_PARAM_LONG(format)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
		Z_PARAM_LONG(stride)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_adopt(return_value, cairo_image_surface_create_for_data((unsigned char *) (uintptr_t) data, (cairo_format_t) format,
		(int) width, (int) height, (int) stride), phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_image_surface_get_data)
{
	zval *z_surface;
	bool copy = false;
	cairo_surface_t *surface;
	unsigned char *data;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(copy)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	data = cairo_image_surface_get_data(surface);
	if (!copy) {
		RETURN_LONG((zend_long) (uintptr_t) data);
	}
	if (data == NULL) {
		RETURN_NULL();
	}
	RETURN_STRINGL((const char *) data, (size_t) cairo_image_surface_get_stride(surface) * (size_t) cairo_image_surface_get_height(surface));
}

ZEND_FUNCTION(cairo_surface_unmap_image)
{
	zval *z_surface, *z_image;
	cairo_surface_t *surface, *image;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OBJECT_OF_CLASS(z_image, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	image = phpcairo_live(z_image, 2);
	if (image == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* cairo destroys the image on every path (cairo-surface.c:833-870): the reference was the handle's. */
	phpcairo_forget(z_image);
	cairo_surface_unmap_image(surface, image);
}

ZEND_FUNCTION(cairo_device_acquire)
{
	zval *z_device;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_ptr(z_device);
	cairo_status_t status = cairo_device_acquire(device);
	if (status == CAIRO_STATUS_SUCCESS && device != NULL) {
		phpcairo_held_add(PHPCAIRO_HELD_DEVICE, device, device);
	}
	RETURN_LONG((zend_long) status);
}

ZEND_FUNCTION(cairo_device_release)
{
	zval *z_device;
	cairo_device_t *device;
	phpcairo_held_kind kind;
	void *drop;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_ptr(z_device);
	if (device == NULL) {
		cairo_device_release(device);
		return;
	}
	/* cairo asserts that the device is acquired (cairo-device.c:447). */
	if (!PHPCAIRO_PROBE_OFF("cairo-device-release") && phpcairo_held_count(device) == 0) {
		zend_argument_value_error(1, "is not acquired: every cairo_device_acquire() on it has been released"); /* binding:cairo-device-release */
		RETURN_THROWS();
	}
	cairo_device_release(device);
	drop = phpcairo_held_take(device, &kind);
	if (drop != NULL) {
		phpcairo_held_drop(kind, drop);
	}
}

ZEND_FUNCTION(cairo_surface_set_device_scale)
{
	zval *z_surface;
	cairo_surface_t *surface;
	double x_scale;
	double y_scale;
	cairo_matrix_t inverse;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_DOUBLE(x_scale)
		Z_PARAM_DOUBLE(y_scale)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* cairo asserts that the new device transform inverts (cairo-surface.c:1822), after returning for a surface in
	 * error or finished. A finished surface is the one create_similar refuses with CAIRO_STATUS_SURFACE_FINISHED. */
	cairo_matrix_init_scale(&inverse, x_scale, y_scale);
	if (!PHPCAIRO_PROBE_OFF("cairo-device-scale") && cairo_surface_status(surface) == CAIRO_STATUS_SUCCESS
		&& cairo_matrix_invert(&inverse) != CAIRO_STATUS_SUCCESS) {
		cairo_surface_t *similar = cairo_surface_create_similar(surface, cairo_surface_get_content(surface), 0, 0);
		bool finished = cairo_surface_status(similar) == CAIRO_STATUS_SURFACE_FINISHED;

		cairo_surface_destroy(similar);
		if (!finished) {
			zend_argument_value_error(x_scale == 0.0 ? 2 : 3, "must not be 0: cairo cannot invert the device scale"); /* binding:cairo-device-scale */
			RETURN_THROWS();
		}
	}
	cairo_surface_set_device_scale(surface, x_scale, y_scale);
}

ZEND_FUNCTION(cairo_device_to_user)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_x;
	double x;
	zval *z_y;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_x)
		Z_PARAM_ZVAL(z_y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x = phpcairo_get_double(z_x);
	y = phpcairo_get_double(z_y);
	cairo_device_to_user(cr, &x, &y);
	phpcairo_set_double(z_x, x);
	phpcairo_set_double(z_y, y);
}

ZEND_FUNCTION(cairo_device_to_user_distance)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_dx;
	double dx;
	zval *z_dy;
	double dy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_dx)
		Z_PARAM_ZVAL(z_dy)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	dx = phpcairo_get_double(z_dx);
	dy = phpcairo_get_double(z_dy);
	cairo_device_to_user_distance(cr, &dx, &dy);
	phpcairo_set_double(z_dx, dx);
	phpcairo_set_double(z_dy, dy);
}

ZEND_FUNCTION(cairo_device_reference)
{
	zval *z_device;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_ptr(z_device);
	cairo_device_t *result = cairo_device_reference(device);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_device_t);
}

ZEND_FUNCTION(cairo_device_get_type)
{
	zval *z_device;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_ptr(z_device);
	zend_long result = (zend_long) cairo_device_get_type(device);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_device_status)
{
	zval *z_device;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_ptr(z_device);
	zend_long result = (zend_long) cairo_device_status(device);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_device_flush)
{
	zval *z_device;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_ptr(z_device);
	cairo_device_flush(device);
}

ZEND_FUNCTION(cairo_device_finish)
{
	zval *z_device;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_ptr(z_device);
	cairo_device_finish(device);
}

ZEND_FUNCTION(cairo_device_get_reference_count)
{
	zval *z_device;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	device = phpcairo_ptr(z_device);
	zend_long result = (zend_long) cairo_device_get_reference_count(device);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_surface_create_similar)
{
	zval *z_other;
	cairo_surface_t *other;
	zend_long content;
	zend_long width;
	zend_long height;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_other, phpcairo_ce_cairo_surface_t)
		Z_PARAM_LONG(content)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	other = phpcairo_live(z_other, 1);
	if (other == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_surface_create_similar(other, (cairo_content_t) content, (int) width, (int) height);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_surface_create_similar_image)
{
	zval *z_other;
	cairo_surface_t *other;
	zend_long format;
	zend_long width;
	zend_long height;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_other, phpcairo_ce_cairo_surface_t)
		Z_PARAM_LONG(format)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	other = phpcairo_live(z_other, 1);
	if (other == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_surface_create_similar_image(other, (cairo_format_t) format, (int) width, (int) height);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_surface_map_to_image)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zval *z_extents = NULL;
	cairo_rectangle_int_t extents;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(z_extents, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (z_extents != NULL && !phpcairo_rectangle_int_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_surface_map_to_image(surface, z_extents != NULL ? &extents : NULL);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_surface_create_for_rectangle)
{
	zval *z_target;
	cairo_surface_t *target;
	double x;
	double y;
	double width;
	double height;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_target, phpcairo_ce_cairo_surface_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
		Z_PARAM_DOUBLE(width)
		Z_PARAM_DOUBLE(height)
	ZEND_PARSE_PARAMETERS_END();

	target = phpcairo_live(z_target, 1);
	if (target == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_surface_create_for_rectangle(target, x, y, width, height);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_surface_create_observer)
{
	zval *z_target;
	cairo_surface_t *target;
	zend_long mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_target, phpcairo_ce_cairo_surface_t)
		Z_PARAM_LONG(mode)
	ZEND_PARSE_PARAMETERS_END();

	target = phpcairo_live(z_target, 1);
	if (target == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_surface_create_observer(target, (cairo_surface_observer_mode_t) mode);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_surface_observer_elapsed)
{
	zval *z_abstract_surface;
	cairo_surface_t *abstract_surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_surface = phpcairo_live(z_abstract_surface, 1);
	if (abstract_surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_surface_observer_elapsed(abstract_surface);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_device_observer_elapsed)
{
	zval *z_abstract_device;
	cairo_device_t *abstract_device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_device = phpcairo_live(z_abstract_device, 1);
	if (abstract_device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_device_observer_elapsed(abstract_device);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_device_observer_paint_elapsed)
{
	zval *z_abstract_device;
	cairo_device_t *abstract_device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_device = phpcairo_live(z_abstract_device, 1);
	if (abstract_device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_device_observer_paint_elapsed(abstract_device);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_device_observer_mask_elapsed)
{
	zval *z_abstract_device;
	cairo_device_t *abstract_device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_device = phpcairo_live(z_abstract_device, 1);
	if (abstract_device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_device_observer_mask_elapsed(abstract_device);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_device_observer_fill_elapsed)
{
	zval *z_abstract_device;
	cairo_device_t *abstract_device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_device = phpcairo_live(z_abstract_device, 1);
	if (abstract_device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_device_observer_fill_elapsed(abstract_device);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_device_observer_stroke_elapsed)
{
	zval *z_abstract_device;
	cairo_device_t *abstract_device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_device = phpcairo_live(z_abstract_device, 1);
	if (abstract_device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_device_observer_stroke_elapsed(abstract_device);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_device_observer_glyphs_elapsed)
{
	zval *z_abstract_device;
	cairo_device_t *abstract_device;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_device, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_device = phpcairo_live(z_abstract_device, 1);
	if (abstract_device == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_device_observer_glyphs_elapsed(abstract_device);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_surface_reference)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_ptr(z_surface);
	cairo_surface_t *result = cairo_surface_reference(surface);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_surface_finish)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_ptr(z_surface);
	cairo_surface_finish(surface);
}

ZEND_FUNCTION(cairo_surface_get_device)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_device_t *result = cairo_surface_get_device(surface);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_device_t);
}

ZEND_FUNCTION(cairo_surface_get_reference_count)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_ptr(z_surface);
	zend_long result = (zend_long) cairo_surface_get_reference_count(surface);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_surface_status)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_surface_status(surface);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_surface_get_type)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_surface_get_type(surface);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_surface_get_content)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_surface_get_content(surface);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_surface_write_to_png)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zend_string *filename;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_PATH_STR(filename)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (php_check_open_basedir(ZSTR_VAL(filename))) {
		RETURN_LONG(CAIRO_STATUS_WRITE_ERROR);
	}
	zend_long result = (zend_long) cairo_surface_write_to_png(surface, ZSTR_VAL(filename));
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_surface_supports_mime_type)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zend_string *mime_type;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_STR(mime_type)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_surface_supports_mime_type(surface, ZSTR_VAL(mime_type));
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_surface_get_font_options)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	options = phpcairo_ptr(z_options);
	cairo_surface_get_font_options(surface, options);
}

ZEND_FUNCTION(cairo_surface_flush)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_flush(surface);
}

ZEND_FUNCTION(cairo_surface_mark_dirty)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_mark_dirty(surface);
}

ZEND_FUNCTION(cairo_surface_mark_dirty_rectangle)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zend_long x;
	zend_long y;
	zend_long width;
	zend_long height;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_mark_dirty_rectangle(surface, (int) x, (int) y, (int) width, (int) height);
}

ZEND_FUNCTION(cairo_surface_get_device_scale)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zval *z_x_scale;
	double x_scale;
	zval *z_y_scale;
	double y_scale;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_ZVAL(z_x_scale)
		Z_PARAM_ZVAL(z_y_scale)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x_scale = phpcairo_get_double(z_x_scale);
	y_scale = phpcairo_get_double(z_y_scale);
	cairo_surface_get_device_scale(surface, &x_scale, &y_scale);
	phpcairo_set_double(z_x_scale, x_scale);
	phpcairo_set_double(z_y_scale, y_scale);
}

ZEND_FUNCTION(cairo_surface_set_device_offset)
{
	zval *z_surface;
	cairo_surface_t *surface;
	double x_offset;
	double y_offset;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_DOUBLE(x_offset)
		Z_PARAM_DOUBLE(y_offset)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_set_device_offset(surface, x_offset, y_offset);
}

ZEND_FUNCTION(cairo_surface_get_device_offset)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zval *z_x_offset;
	double x_offset;
	zval *z_y_offset;
	double y_offset;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_ZVAL(z_x_offset)
		Z_PARAM_ZVAL(z_y_offset)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x_offset = phpcairo_get_double(z_x_offset);
	y_offset = phpcairo_get_double(z_y_offset);
	cairo_surface_get_device_offset(surface, &x_offset, &y_offset);
	phpcairo_set_double(z_x_offset, x_offset);
	phpcairo_set_double(z_y_offset, y_offset);
}

ZEND_FUNCTION(cairo_surface_set_fallback_resolution)
{
	zval *z_surface;
	cairo_surface_t *surface;
	double x_pixels_per_inch;
	double y_pixels_per_inch;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_DOUBLE(x_pixels_per_inch)
		Z_PARAM_DOUBLE(y_pixels_per_inch)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_set_fallback_resolution(surface, x_pixels_per_inch, y_pixels_per_inch);
}

ZEND_FUNCTION(cairo_surface_get_fallback_resolution)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zval *z_x_pixels_per_inch;
	double x_pixels_per_inch;
	zval *z_y_pixels_per_inch;
	double y_pixels_per_inch;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_ZVAL(z_x_pixels_per_inch)
		Z_PARAM_ZVAL(z_y_pixels_per_inch)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x_pixels_per_inch = phpcairo_get_double(z_x_pixels_per_inch);
	y_pixels_per_inch = phpcairo_get_double(z_y_pixels_per_inch);
	cairo_surface_get_fallback_resolution(surface, &x_pixels_per_inch, &y_pixels_per_inch);
	phpcairo_set_double(z_x_pixels_per_inch, x_pixels_per_inch);
	phpcairo_set_double(z_y_pixels_per_inch, y_pixels_per_inch);
}

ZEND_FUNCTION(cairo_surface_copy_page)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_copy_page(surface);
}

ZEND_FUNCTION(cairo_surface_show_page)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_show_page(surface);
}

ZEND_FUNCTION(cairo_surface_has_show_text_glyphs)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_surface_has_show_text_glyphs(surface);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_image_surface_create)
{
	zend_long format;
	zend_long width;
	zend_long height;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(format)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	cairo_surface_t *result = cairo_image_surface_create((cairo_format_t) format, (int) width, (int) height);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_format_stride_for_width)
{
	zend_long format;
	zend_long width;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(format)
		Z_PARAM_LONG(width)
	ZEND_PARSE_PARAMETERS_END();

	zend_long result = (zend_long) cairo_format_stride_for_width((cairo_format_t) format, (int) width);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_image_surface_get_format)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_image_surface_get_format(surface);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_image_surface_get_width)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_image_surface_get_width(surface);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_image_surface_get_height)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_image_surface_get_height(surface);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_image_surface_get_stride)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_image_surface_get_stride(surface);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_image_surface_create_from_png)
{
	zend_string *filename;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(filename)
	ZEND_PARSE_PARAMETERS_END();

	if (php_check_open_basedir(ZSTR_VAL(filename))) {
		RETURN_NULL();
	}
	cairo_surface_t *result = cairo_image_surface_create_from_png(ZSTR_VAL(filename));
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_recording_surface_create)
{
	zend_long content;
	zval *z_extents = NULL;
	cairo_rectangle_t extents;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(content)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(z_extents, phpcairo_ce_cairo_rectangle_t)
	ZEND_PARSE_PARAMETERS_END();

	if (z_extents != NULL && !phpcairo_rectangle_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_recording_surface_create((cairo_content_t) content, z_extents != NULL ? &extents : NULL);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_recording_surface_ink_extents)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zval *z_x0;
	double x0;
	zval *z_y0;
	double y0;
	zval *z_width;
	double width;
	zval *z_height;
	double height;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_ZVAL(z_x0)
		Z_PARAM_ZVAL(z_y0)
		Z_PARAM_ZVAL(z_width)
		Z_PARAM_ZVAL(z_height)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x0 = phpcairo_get_double(z_x0);
	y0 = phpcairo_get_double(z_y0);
	width = phpcairo_get_double(z_width);
	height = phpcairo_get_double(z_height);
	cairo_recording_surface_ink_extents(surface, &x0, &y0, &width, &height);
	phpcairo_set_double(z_x0, x0);
	phpcairo_set_double(z_y0, y0);
	phpcairo_set_double(z_width, width);
	phpcairo_set_double(z_height, height);
}

ZEND_FUNCTION(cairo_recording_surface_get_extents)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zval *z_extents;
	cairo_rectangle_t extents;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OBJECT_OF_CLASS(z_extents, phpcairo_ce_cairo_rectangle_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_rectangle_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	bool result = cairo_recording_surface_get_extents(surface, &extents);
	phpcairo_rectangle_out(z_extents, &extents);
	RETVAL_BOOL(result);
}

void phpcairo_register_surface(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

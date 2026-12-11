/* cairo.h: patterns: solid, surface, gradient, mesh and raster-source. */

#include "runtime.h"
#include "../stubs/cairo_pattern_arginfo.h"

ZEND_FUNCTION(cairo_pattern_destroy)
{
	zval *z_pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_pattern);
}

ZEND_FUNCTION(cairo_pattern_set_user_data)
{
	zval *z_pattern, *key, *user_data;
	zend_fcall_info destroy = empty_fcall_info;
	zend_fcall_info_cache destroy_cache = empty_fcall_info_cache;
	cairo_pattern_t *pattern;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
		Z_PARAM_ZVAL(user_data)
		Z_PARAM_FUNC_OR_NULL(destroy, destroy_cache)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_user_data_rec(key, user_data, &destroy);
	RETURN_LONG(phpcairo_user_data_status(cairo_pattern_set_user_data(pattern, phpcairo_user_data_key(key), rec, phpcairo_user_data_destroy(rec)), rec));
}

ZEND_FUNCTION(cairo_pattern_get_user_data)
{
	zval *z_pattern, *key;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_user_data_value(return_value, cairo_pattern_get_user_data(pattern, phpcairo_user_data_key(key)));
}

ZEND_FUNCTION(cairo_pattern_get_surface)
{
	zval *z_pattern, *z_surface;
	cairo_pattern_t *pattern;
	cairo_surface_t *surface = NULL;
	cairo_status_t status;
	zval handle;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_ZVAL(z_surface)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	status = cairo_pattern_get_surface(pattern, &surface);
	phpcairo_borrow(&handle, surface, phpcairo_ce_cairo_surface_t);
	ZEND_TRY_ASSIGN_REF_TMP(z_surface, &handle);
	RETURN_LONG(status);
}

ZEND_FUNCTION(cairo_mesh_pattern_get_path)
{
	zval *z_pattern;
	zend_long patch_num;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(patch_num)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_path_new(return_value, cairo_mesh_pattern_get_path(pattern, (unsigned int) patch_num), true);
}

/* ---- raster sources ---- */

/*
 * A raster-source pattern made here has a record as its callback data: { data, acquire, release, snapshot,
 * copy, finish }. Each pattern has its own: cairo copies a pattern with memcpy() and then calls copy
 * (cairo-raster-source-pattern.c:94-110), where the copy gets a record of its own, and every pattern ends in
 * finish (cairo-pattern.c _cairo_pattern_fini), where its record goes. Both are always the binding's; the PHP
 * copy and finish callables are called from them when set. The handles a callable gets hold no reference:
 * cairo hands patterns whose count is 0 (a copy in the making, a pattern being finished, a stack copy).
 */
enum { RS_DATA, RS_ACQUIRE, RS_RELEASE, RS_SNAPSHOT, RS_COPY, RS_FINISH };

static void raster_finish(cairo_pattern_t *pattern, void *callback_data);

/* The pattern's record, when the binding made the pattern; NULL otherwise. */
static phpcairo_rec *raster_rec(cairo_pattern_t *pattern)
{
	if (cairo_pattern_get_type(pattern) != CAIRO_PATTERN_TYPE_RASTER_SOURCE || cairo_raster_source_pattern_get_finish(pattern) != raster_finish) {
		return NULL;
	}
	return cairo_raster_source_pattern_get_callback_data(pattern);
}

/* The callable at slot i of a record this thread may call, or NULL. */
static zval *raster_callable(phpcairo_rec *rec, int i)
{
	if (!phpcairo_rec_here(rec) || Z_ISUNDEF(rec->v[i]) || Z_TYPE(rec->v[i]) == IS_NULL) {
		return NULL;
	}
	return &rec->v[i];
}

static cairo_surface_t *raster_acquire(cairo_pattern_t *pattern, void *callback_data, cairo_surface_t *target, const cairo_rectangle_int_t *extents)
{
	phpcairo_rec *rec = callback_data;
	zval *fn = raster_callable(rec, RS_ACQUIRE);
	cairo_surface_t *surface = NULL;
	zval args[4], rv;

	if (fn == NULL) {
		return NULL;
	}
	phpcairo_scoped(&args[0], pattern, phpcairo_ce_cairo_pattern_t);
	ZVAL_COPY(&args[1], &rec->v[RS_DATA]);
	phpcairo_scoped(&args[2], target, phpcairo_ce_cairo_surface_t);
	phpcairo_rectangle_int_new(&args[3], extents);
	if (phpcairo_call(rec, fn, &rv, 4, args)) {
		/* cairo gives the surface back to release, which drops this reference. */
		if (Z_TYPE(rv) == IS_OBJECT && Z_OBJCE(rv) == phpcairo_ce_cairo_surface_t && phpcairo_ptr(&rv) != NULL) {
			surface = cairo_surface_reference(phpcairo_ptr(&rv));
		}
		zval_ptr_dtor(&rv);
	}
	phpcairo_unscope(&args[0]);
	zval_ptr_dtor(&args[1]);
	phpcairo_unscope(&args[2]);
	zval_ptr_dtor(&args[3]);
	return surface;
}

static void raster_release(cairo_pattern_t *pattern, void *callback_data, cairo_surface_t *surface)
{
	phpcairo_rec *rec = callback_data;
	zval *fn = raster_callable(rec, RS_RELEASE);
	zval args[3], rv;

	if (fn != NULL) {
		phpcairo_scoped(&args[0], pattern, phpcairo_ce_cairo_pattern_t);
		ZVAL_COPY(&args[1], &rec->v[RS_DATA]);
		phpcairo_scoped(&args[2], surface, phpcairo_ce_cairo_surface_t);
		if (phpcairo_call(rec, fn, &rv, 3, args)) {
			zval_ptr_dtor(&rv);
		}
		phpcairo_unscope(&args[0]);
		zval_ptr_dtor(&args[1]);
		phpcairo_unscope(&args[2]);
	}
	cairo_surface_destroy(surface);
}

static cairo_status_t raster_snapshot(cairo_pattern_t *pattern, void *callback_data)
{
	phpcairo_rec *rec = callback_data;
	zval *fn = raster_callable(rec, RS_SNAPSHOT);
	cairo_status_t status = CAIRO_STATUS_USER_FONT_ERROR;
	zval args[2], rv;

	if (fn == NULL) {
		return phpcairo_rec_here(rec) ? CAIRO_STATUS_SUCCESS : CAIRO_STATUS_USER_FONT_ERROR;
	}
	phpcairo_scoped(&args[0], pattern, phpcairo_ce_cairo_pattern_t);
	ZVAL_COPY(&args[1], &rec->v[RS_DATA]);
	if (phpcairo_call(rec, fn, &rv, 2, args)) {
		status = (cairo_status_t) zval_get_long(&rv);
		zval_ptr_dtor(&rv);
	}
	phpcairo_unscope(&args[0]);
	zval_ptr_dtor(&args[1]);
	return status;
}

static cairo_status_t raster_copy(cairo_pattern_t *pattern, void *callback_data, const cairo_pattern_t *other)
{
	phpcairo_rec *rec = callback_data, *copy;
	zval *fn;
	cairo_status_t status = CAIRO_STATUS_SUCCESS;
	zval args[3], rv;

	if (rec == NULL) {
		return CAIRO_STATUS_SUCCESS;
	}
	if (phpcairo_rec_here(rec)) {
		copy = phpcairo_rec_new();
		for (int i = 0; i < PHPCAIRO_REC_VALUES; i++) {
			ZVAL_COPY(&copy->v[i], &rec->v[i]);
		}
	} else {
		copy = phpcairo_rec_dead();
	}
	cairo_raster_source_pattern_set_callback_data(pattern, copy);
	fn = raster_callable(copy, RS_COPY);
	if (fn != NULL) {
		status = CAIRO_STATUS_USER_FONT_ERROR;
		phpcairo_scoped(&args[0], pattern, phpcairo_ce_cairo_pattern_t);
		ZVAL_COPY(&args[1], &copy->v[RS_DATA]);
		phpcairo_scoped(&args[2], (cairo_pattern_t *) other, phpcairo_ce_cairo_pattern_t);
		if (phpcairo_call(copy, fn, &rv, 3, args)) {
			status = (cairo_status_t) zval_get_long(&rv);
			zval_ptr_dtor(&rv);
		}
		phpcairo_unscope(&args[0]);
		zval_ptr_dtor(&args[1]);
		phpcairo_unscope(&args[2]);
	}
	/* A copy that failed is freed without finish (_cairo_pattern_create_copy): its record goes now. */
	if (status != CAIRO_STATUS_SUCCESS) {
		cairo_raster_source_pattern_set_callback_data(pattern, NULL);
		phpcairo_rec_free(copy);
	}
	return status;
}

static void raster_finish(cairo_pattern_t *pattern, void *callback_data)
{
	phpcairo_rec *rec = callback_data;
	zval *fn = raster_callable(rec, RS_FINISH);
	zval args[2], rv;

	if (rec == NULL) {
		return;
	}
	if (fn != NULL) {
		phpcairo_scoped(&args[0], pattern, phpcairo_ce_cairo_pattern_t);
		ZVAL_COPY(&args[1], &rec->v[RS_DATA]);
		if (phpcairo_call(rec, fn, &rv, 2, args)) {
			zval_ptr_dtor(&rv);
		}
		phpcairo_unscope(&args[0]);
		zval_ptr_dtor(&args[1]);
	}
	phpcairo_rec_free(rec);
}

/* rec->v[i] = the callable, or undef for null. */
static void raster_store(phpcairo_rec *rec, int i, zend_fcall_info *fci)
{
	zval old;

	ZVAL_COPY_VALUE(&old, &rec->v[i]);
	if (ZEND_FCI_INITIALIZED(*fci)) {
		ZVAL_COPY(&rec->v[i], &fci->function_name);
	} else {
		ZVAL_UNDEF(&rec->v[i]);
	}
	zval_ptr_dtor(&old);
}

/* rv = the callable at slot i of the pattern's record, or null. */
static void raster_get(zval *return_value, cairo_pattern_t *pattern, int i)
{
	phpcairo_rec *rec = raster_rec(pattern);

	if (!phpcairo_rec_here(rec) || Z_ISUNDEF(rec->v[i])) {
		RETURN_NULL();
	}
	RETURN_COPY(&rec->v[i]);
}

ZEND_FUNCTION(cairo_pattern_create_raster_source)
{
	zval *user_data;
	zend_long content, width, height;
	phpcairo_rec *rec;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_ZVAL(user_data)
		Z_PARAM_LONG(content)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	rec = phpcairo_rec_new();
	ZVAL_COPY(&rec->v[RS_DATA], user_data);
	pattern = cairo_pattern_create_raster_source(rec, (cairo_content_t) content, (int) width, (int) height);
	if (cairo_pattern_status(pattern) != CAIRO_STATUS_SUCCESS) {
		/* The nil pattern: nothing keeps or finishes the record. */
		phpcairo_rec_free(rec);
	} else {
		cairo_raster_source_pattern_set_copy(pattern, raster_copy);
		cairo_raster_source_pattern_set_finish(pattern, raster_finish);
	}
	phpcairo_adopt(return_value, pattern, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_raster_source_pattern_set_callback_data)
{
	zval *z_pattern, *data;
	cairo_pattern_t *pattern;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_ZVAL(data)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = raster_rec(pattern);
	if (phpcairo_rec_here(rec)) {
		zval old;

		ZVAL_COPY_VALUE(&old, &rec->v[RS_DATA]);
		ZVAL_COPY(&rec->v[RS_DATA], data);
		zval_ptr_dtor(&old);
	}
}

ZEND_FUNCTION(cairo_raster_source_pattern_get_callback_data)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = raster_rec(pattern);
	if (!phpcairo_rec_here(rec)) {
		RETURN_NULL();
	}
	RETURN_COPY(&rec->v[RS_DATA]);
}

ZEND_FUNCTION(cairo_raster_source_pattern_set_acquire)
{
	zval *z_pattern;
	zend_fcall_info acquire = empty_fcall_info, release = empty_fcall_info;
	zend_fcall_info_cache acquire_cache = empty_fcall_info_cache, release_cache = empty_fcall_info_cache;
	cairo_pattern_t *pattern;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_FUNC_OR_NULL(acquire, acquire_cache)
		Z_PARAM_FUNC_OR_NULL(release, release_cache)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = raster_rec(pattern);
	if (!phpcairo_rec_here(rec)) {
		return;
	}
	raster_store(rec, RS_ACQUIRE, &acquire);
	raster_store(rec, RS_RELEASE, &release);
	/* The binding's release drops the reference its acquire took, so the two are set together. */
	cairo_raster_source_pattern_set_acquire(pattern, ZEND_FCI_INITIALIZED(acquire) ? raster_acquire : NULL,
		ZEND_FCI_INITIALIZED(acquire) ? raster_release : NULL);
}

ZEND_FUNCTION(cairo_raster_source_pattern_get_acquire)
{
	zval *z_pattern, *z_acquire, *z_release;
	cairo_pattern_t *pattern;
	zval value;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_ZVAL(z_acquire)
		Z_PARAM_ZVAL(z_release)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	raster_get(&value, pattern, RS_ACQUIRE);
	ZEND_TRY_ASSIGN_REF_TMP(z_acquire, &value);
	raster_get(&value, pattern, RS_RELEASE);
	ZEND_TRY_ASSIGN_REF_TMP(z_release, &value);
}

ZEND_FUNCTION(cairo_raster_source_pattern_set_snapshot)
{
	zval *z_pattern;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	cairo_pattern_t *pattern;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = raster_rec(pattern);
	if (!phpcairo_rec_here(rec)) {
		return;
	}
	raster_store(rec, RS_SNAPSHOT, &fci);
	cairo_raster_source_pattern_set_snapshot(pattern, ZEND_FCI_INITIALIZED(fci) ? raster_snapshot : NULL);
}

ZEND_FUNCTION(cairo_raster_source_pattern_get_snapshot)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	raster_get(return_value, pattern, RS_SNAPSHOT);
}

ZEND_FUNCTION(cairo_raster_source_pattern_set_copy)
{
	zval *z_pattern;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	cairo_pattern_t *pattern;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = raster_rec(pattern);
	if (!phpcairo_rec_here(rec)) {
		return;
	}
	raster_store(rec, RS_COPY, &fci);
}

ZEND_FUNCTION(cairo_raster_source_pattern_get_copy)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	raster_get(return_value, pattern, RS_COPY);
}

ZEND_FUNCTION(cairo_raster_source_pattern_set_finish)
{
	zval *z_pattern;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	cairo_pattern_t *pattern;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = raster_rec(pattern);
	if (!phpcairo_rec_here(rec)) {
		return;
	}
	raster_store(rec, RS_FINISH, &fci);
}

ZEND_FUNCTION(cairo_raster_source_pattern_get_finish)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	raster_get(return_value, pattern, RS_FINISH);
}

ZEND_FUNCTION(cairo_pattern_set_dither)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long dither;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(dither)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_set_dither(pattern, (cairo_dither_t) dither);
}

ZEND_FUNCTION(cairo_pattern_get_dither)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_pattern_get_dither(pattern);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_create_rgb)
{
	double red;
	double green;
	double blue;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
	ZEND_PARSE_PARAMETERS_END();

	cairo_pattern_t *result = cairo_pattern_create_rgb(red, green, blue);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_pattern_create_rgba)
{
	double red;
	double green;
	double blue;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	cairo_pattern_t *result = cairo_pattern_create_rgba(red, green, blue, alpha);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_pattern_create_for_surface)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_ptr(z_surface);
	cairo_pattern_t *result = cairo_pattern_create_for_surface(surface);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_pattern_create_linear)
{
	double x0;
	double y0;
	double x1;
	double y1;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_DOUBLE(x0)
		Z_PARAM_DOUBLE(y0)
		Z_PARAM_DOUBLE(x1)
		Z_PARAM_DOUBLE(y1)
	ZEND_PARSE_PARAMETERS_END();

	cairo_pattern_t *result = cairo_pattern_create_linear(x0, y0, x1, y1);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_pattern_create_radial)
{
	double cx0;
	double cy0;
	double radius0;
	double cx1;
	double cy1;
	double radius1;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_DOUBLE(cx0)
		Z_PARAM_DOUBLE(cy0)
		Z_PARAM_DOUBLE(radius0)
		Z_PARAM_DOUBLE(cx1)
		Z_PARAM_DOUBLE(cy1)
		Z_PARAM_DOUBLE(radius1)
	ZEND_PARSE_PARAMETERS_END();

	cairo_pattern_t *result = cairo_pattern_create_radial(cx0, cy0, radius0, cx1, cy1, radius1);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_pattern_create_mesh)
{
	ZEND_PARSE_PARAMETERS_NONE();

	cairo_pattern_t *result = cairo_pattern_create_mesh();
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_pattern_reference)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_ptr(z_pattern);
	cairo_pattern_t *result = cairo_pattern_reference(pattern);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_pattern_get_reference_count)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_ptr(z_pattern);
	zend_long result = (zend_long) cairo_pattern_get_reference_count(pattern);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_status)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_pattern_status(pattern);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_get_type)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_pattern_get_type(pattern);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_add_color_stop_rgb)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	double offset;
	double red;
	double green;
	double blue;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_DOUBLE(offset)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_add_color_stop_rgb(pattern, offset, red, green, blue);
}

ZEND_FUNCTION(cairo_pattern_add_color_stop_rgba)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	double offset;
	double red;
	double green;
	double blue;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_DOUBLE(offset)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_add_color_stop_rgba(pattern, offset, red, green, blue, alpha);
}

ZEND_FUNCTION(cairo_mesh_pattern_begin_patch)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_mesh_pattern_begin_patch(pattern);
}

ZEND_FUNCTION(cairo_mesh_pattern_end_patch)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_mesh_pattern_end_patch(pattern);
}

ZEND_FUNCTION(cairo_mesh_pattern_curve_to)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	double x1;
	double y1;
	double x2;
	double y2;
	double x3;
	double y3;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_DOUBLE(x1)
		Z_PARAM_DOUBLE(y1)
		Z_PARAM_DOUBLE(x2)
		Z_PARAM_DOUBLE(y2)
		Z_PARAM_DOUBLE(x3)
		Z_PARAM_DOUBLE(y3)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_mesh_pattern_curve_to(pattern, x1, y1, x2, y2, x3, y3);
}

ZEND_FUNCTION(cairo_mesh_pattern_line_to)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_mesh_pattern_line_to(pattern, x, y);
}

ZEND_FUNCTION(cairo_mesh_pattern_move_to)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_mesh_pattern_move_to(pattern, x, y);
}

ZEND_FUNCTION(cairo_mesh_pattern_set_control_point)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long point_num;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(point_num)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_mesh_pattern_set_control_point(pattern, (unsigned int) point_num, x, y);
}

ZEND_FUNCTION(cairo_mesh_pattern_set_corner_color_rgb)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long corner_num;
	double red;
	double green;
	double blue;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(corner_num)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_mesh_pattern_set_corner_color_rgb(pattern, (unsigned int) corner_num, red, green, blue);
}

ZEND_FUNCTION(cairo_mesh_pattern_set_corner_color_rgba)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long corner_num;
	double red;
	double green;
	double blue;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(corner_num)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_mesh_pattern_set_corner_color_rgba(pattern, (unsigned int) corner_num, red, green, blue, alpha);
}

ZEND_FUNCTION(cairo_pattern_set_matrix)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_pattern_set_matrix(pattern, &matrix);
}

ZEND_FUNCTION(cairo_pattern_get_matrix)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_pattern_get_matrix(pattern, &matrix);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_pattern_set_extend)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long extend;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(extend)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_set_extend(pattern, (cairo_extend_t) extend);
}

ZEND_FUNCTION(cairo_pattern_get_extend)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_pattern_get_extend(pattern);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_set_filter)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long filter;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(filter)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_set_filter(pattern, (cairo_filter_t) filter);
}

ZEND_FUNCTION(cairo_pattern_get_filter)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_pattern_get_filter(pattern);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_get_rgba)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zval *z_red;
	double red;
	zval *z_green;
	double green;
	zval *z_blue;
	double blue;
	zval *z_alpha;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_ZVAL(z_red)
		Z_PARAM_ZVAL(z_green)
		Z_PARAM_ZVAL(z_blue)
		Z_PARAM_ZVAL(z_alpha)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	red = phpcairo_get_double(z_red);
	green = phpcairo_get_double(z_green);
	blue = phpcairo_get_double(z_blue);
	alpha = phpcairo_get_double(z_alpha);
	zend_long result = (zend_long) cairo_pattern_get_rgba(pattern, &red, &green, &blue, &alpha);
	phpcairo_set_double(z_red, red);
	phpcairo_set_double(z_green, green);
	phpcairo_set_double(z_blue, blue);
	phpcairo_set_double(z_alpha, alpha);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_get_color_stop_rgba)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long index;
	zval *z_offset;
	double offset;
	zval *z_red;
	double red;
	zval *z_green;
	double green;
	zval *z_blue;
	double blue;
	zval *z_alpha;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(index)
		Z_PARAM_ZVAL(z_offset)
		Z_PARAM_ZVAL(z_red)
		Z_PARAM_ZVAL(z_green)
		Z_PARAM_ZVAL(z_blue)
		Z_PARAM_ZVAL(z_alpha)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	offset = phpcairo_get_double(z_offset);
	red = phpcairo_get_double(z_red);
	green = phpcairo_get_double(z_green);
	blue = phpcairo_get_double(z_blue);
	alpha = phpcairo_get_double(z_alpha);
	zend_long result = (zend_long) cairo_pattern_get_color_stop_rgba(pattern, (int) index, &offset, &red, &green, &blue, &alpha);
	phpcairo_set_double(z_offset, offset);
	phpcairo_set_double(z_red, red);
	phpcairo_set_double(z_green, green);
	phpcairo_set_double(z_blue, blue);
	phpcairo_set_double(z_alpha, alpha);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_get_color_stop_count)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zval *z_count;
	int count;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_ZVAL(z_count)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	count = (int) phpcairo_get_long(z_count);
	zend_long result = (zend_long) cairo_pattern_get_color_stop_count(pattern, &count);
	phpcairo_set_long(z_count, (zend_long) count);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_get_linear_points)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zval *z_x0;
	double x0;
	zval *z_y0;
	double y0;
	zval *z_x1;
	double x1;
	zval *z_y1;
	double y1;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_ZVAL(z_x0)
		Z_PARAM_ZVAL(z_y0)
		Z_PARAM_ZVAL(z_x1)
		Z_PARAM_ZVAL(z_y1)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x0 = phpcairo_get_double(z_x0);
	y0 = phpcairo_get_double(z_y0);
	x1 = phpcairo_get_double(z_x1);
	y1 = phpcairo_get_double(z_y1);
	zend_long result = (zend_long) cairo_pattern_get_linear_points(pattern, &x0, &y0, &x1, &y1);
	phpcairo_set_double(z_x0, x0);
	phpcairo_set_double(z_y0, y0);
	phpcairo_set_double(z_x1, x1);
	phpcairo_set_double(z_y1, y1);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_pattern_get_radial_circles)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zval *z_x0;
	double x0;
	zval *z_y0;
	double y0;
	zval *z_r0;
	double r0;
	zval *z_x1;
	double x1;
	zval *z_y1;
	double y1;
	zval *z_r1;
	double r1;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_ZVAL(z_x0)
		Z_PARAM_ZVAL(z_y0)
		Z_PARAM_ZVAL(z_r0)
		Z_PARAM_ZVAL(z_x1)
		Z_PARAM_ZVAL(z_y1)
		Z_PARAM_ZVAL(z_r1)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x0 = phpcairo_get_double(z_x0);
	y0 = phpcairo_get_double(z_y0);
	r0 = phpcairo_get_double(z_r0);
	x1 = phpcairo_get_double(z_x1);
	y1 = phpcairo_get_double(z_y1);
	r1 = phpcairo_get_double(z_r1);
	zend_long result = (zend_long) cairo_pattern_get_radial_circles(pattern, &x0, &y0, &r0, &x1, &y1, &r1);
	phpcairo_set_double(z_x0, x0);
	phpcairo_set_double(z_y0, y0);
	phpcairo_set_double(z_r0, r0);
	phpcairo_set_double(z_x1, x1);
	phpcairo_set_double(z_y1, y1);
	phpcairo_set_double(z_r1, r1);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_mesh_pattern_get_patch_count)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zval *z_count;
	unsigned int count;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_ZVAL(z_count)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	count = (unsigned int) phpcairo_get_long(z_count);
	zend_long result = (zend_long) cairo_mesh_pattern_get_patch_count(pattern, &count);
	phpcairo_set_long(z_count, (zend_long) count);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_mesh_pattern_get_corner_color_rgba)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long patch_num;
	zend_long corner_num;
	zval *z_red;
	double red;
	zval *z_green;
	double green;
	zval *z_blue;
	double blue;
	zval *z_alpha;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(patch_num)
		Z_PARAM_LONG(corner_num)
		Z_PARAM_ZVAL(z_red)
		Z_PARAM_ZVAL(z_green)
		Z_PARAM_ZVAL(z_blue)
		Z_PARAM_ZVAL(z_alpha)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	red = phpcairo_get_double(z_red);
	green = phpcairo_get_double(z_green);
	blue = phpcairo_get_double(z_blue);
	alpha = phpcairo_get_double(z_alpha);
	zend_long result = (zend_long) cairo_mesh_pattern_get_corner_color_rgba(pattern, (unsigned int) patch_num, (unsigned int) corner_num, &red, &green, &blue, &alpha);
	phpcairo_set_double(z_red, red);
	phpcairo_set_double(z_green, green);
	phpcairo_set_double(z_blue, blue);
	phpcairo_set_double(z_alpha, alpha);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_mesh_pattern_get_control_point)
{
	zval *z_pattern;
	cairo_pattern_t *pattern;
	zend_long patch_num;
	zend_long point_num;
	zval *z_x;
	double x;
	zval *z_y;
	double y;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
		Z_PARAM_LONG(patch_num)
		Z_PARAM_LONG(point_num)
		Z_PARAM_ZVAL(z_x)
		Z_PARAM_ZVAL(z_y)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpcairo_live(z_pattern, 1);
	if (pattern == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x = phpcairo_get_double(z_x);
	y = phpcairo_get_double(z_y);
	zend_long result = (zend_long) cairo_mesh_pattern_get_control_point(pattern, (unsigned int) patch_num, (unsigned int) point_num, &x, &y);
	phpcairo_set_double(z_x, x);
	phpcairo_set_double(z_y, y);
	RETVAL_LONG(result);
}

void phpcairo_register_pattern(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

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

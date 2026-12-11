ZEND_FUNCTION(cairo_destroy)
{
	zval *z_cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_cr);
}

ZEND_FUNCTION(cairo_set_user_data)
{
	zval *z_cr, *key, *user_data;
	zend_fcall_info destroy = empty_fcall_info;
	zend_fcall_info_cache destroy_cache = empty_fcall_info_cache;
	cairo_t *cr;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
		Z_PARAM_ZVAL(user_data)
		Z_PARAM_FUNC_OR_NULL(destroy, destroy_cache)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_user_data_rec(key, user_data, &destroy);
	RETURN_LONG(phpcairo_user_data_status(cairo_set_user_data(cr, phpcairo_user_data_key(key), rec, phpcairo_user_data_destroy(rec)), rec));
}

ZEND_FUNCTION(cairo_get_user_data)
{
	zval *z_cr, *key;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_user_data_value(return_value, cairo_get_user_data(cr, phpcairo_user_data_key(key)));
}

ZEND_FUNCTION(cairo_set_dash)
{
	zval *z_cr;
	HashTable *dashes;
	zend_long num_dashes;
	double offset;
	cairo_t *cr;
	double *values;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ARRAY_HT(dashes)
		Z_PARAM_LONG(num_dashes)
		Z_PARAM_DOUBLE(offset)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	values = phpcairo_doubles_in(dashes, (int) num_dashes);
	cairo_set_dash(cr, values, (int) num_dashes, offset);
	if (values != NULL) {
		efree(values);
	}
}

ZEND_FUNCTION(cairo_get_dash)
{
	zval *z_cr, *z_dashes, *z_offset;
	cairo_t *cr;
	double *dashes = NULL;
	double offset;
	int count;
	zval list;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_dashes)
		Z_PARAM_ZVAL(z_offset)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* The C caller's array has cairo_get_dash_count() elements. */
	count = cairo_get_dash_count(cr);
	if (count > 0) {
		dashes = safe_emalloc((size_t) count, sizeof(double), 0);
	}
	offset = phpcairo_get_double(z_offset);
	cairo_get_dash(cr, dashes, &offset);
	array_init_size(&list, count > 0 ? (uint32_t) count : 0);
	for (int i = 0; i < count; i++) {
		add_next_index_double(&list, dashes[i]);
	}
	if (dashes != NULL) {
		efree(dashes);
	}
	ZEND_TRY_ASSIGN_REF_ARR(z_dashes, Z_ARR(list));
	phpcairo_set_double(z_offset, offset);
}

ZEND_FUNCTION(cairo_copy_path)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_path_new(return_value, cairo_copy_path(cr), true);
}

ZEND_FUNCTION(cairo_copy_path_flat)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_path_new(return_value, cairo_copy_path_flat(cr), true);
}

ZEND_FUNCTION(cairo_append_path)
{
	zval *z_cr, *z_path;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_path, phpcairo_ce_cairo_path_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_append_path(cr, phpcairo_ptr(z_path));
}

ZEND_FUNCTION(cairo_path_destroy)
{
	zval *z_path;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_path, phpcairo_ce_cairo_path_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_path);
}

ZEND_FUNCTION(cairo_copy_clip_rectangle_list)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_record(return_value, cairo_copy_clip_rectangle_list(cr), phpcairo_ce_cairo_rectangle_list_t, true);
}

ZEND_FUNCTION(cairo_rectangle_list_destroy)
{
	zval *z_list;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_list, phpcairo_ce_cairo_rectangle_list_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_list);
}

ZEND_FUNCTION(cairo_push_group_with_content)
{
	zval *z_cr;
	cairo_t *cr;
	zend_long content;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_LONG(content)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* cairo makes the group's surface without checking the content; any other value reaches an assert in
	 * _cairo_format_from_content (cairo-image-surface.c:705). A context in error returns first. */
	if (!PHPCAIRO_PROBE_OFF("cairo-group-content") && cairo_status(cr) == CAIRO_STATUS_SUCCESS
		&& content != CAIRO_CONTENT_COLOR && content != CAIRO_CONTENT_ALPHA && content != CAIRO_CONTENT_COLOR_ALPHA) {
		zend_argument_value_error(2, "must be CAIRO_CONTENT_COLOR, CAIRO_CONTENT_ALPHA or CAIRO_CONTENT_COLOR_ALPHA"); /* binding:cairo-group-content */
		RETURN_THROWS();
	}
	cairo_push_group_with_content(cr, (cairo_content_t) content);
}

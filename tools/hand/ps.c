ZEND_FUNCTION(cairo_ps_surface_create_for_stream)
{
	zval *closure;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	double width_in_points, height_in_points;
	phpcairo_rec *rec = NULL;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
		Z_PARAM_ZVAL(closure)
		Z_PARAM_DOUBLE(width_in_points)
		Z_PARAM_DOUBLE(height_in_points)
	ZEND_PARSE_PARAMETERS_END();

	/* A null write_func is C's NULL: cairo writes nowhere. */
	if (ZEND_FCI_INITIALIZED(fci)) {
		rec = phpcairo_stream_rec(&fci.function_name, closure);
	}
	surface = cairo_ps_surface_create_for_stream(rec != NULL ? phpcairo_write_trampoline : NULL, rec, width_in_points, height_in_points);
	if (rec != NULL) {
		phpcairo_surface_keep(surface, rec);
	}
	phpcairo_adopt(return_value, surface, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_ps_get_levels)
{
	zval *z_levels, *z_num_levels;
	cairo_ps_level_t const *levels = NULL;
	int num_levels = 0;
	zval list;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(z_levels)
		Z_PARAM_ZVAL(z_num_levels)
	ZEND_PARSE_PARAMETERS_END();

	cairo_ps_get_levels(&levels, &num_levels);
	array_init_size(&list, num_levels > 0 ? (uint32_t) num_levels : 0);
	for (int i = 0; levels != NULL && i < num_levels; i++) {
		add_next_index_long(&list, levels[i]);
	}
	ZEND_TRY_ASSIGN_REF_ARR(z_levels, Z_ARR(list));
	phpcairo_set_long(z_num_levels, num_levels);
}

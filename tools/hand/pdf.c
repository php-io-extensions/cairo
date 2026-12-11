ZEND_FUNCTION(cairo_pdf_surface_create_for_stream)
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
	surface = cairo_pdf_surface_create_for_stream(rec != NULL ? phpcairo_write_trampoline : NULL, rec, width_in_points, height_in_points);
	if (rec != NULL) {
		phpcairo_surface_keep(surface, rec);
	}
	phpcairo_adopt(return_value, surface, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_pdf_get_versions)
{
	zval *z_versions, *z_num_versions;
	cairo_pdf_version_t const *versions = NULL;
	int num_versions = 0;
	zval list;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(z_versions)
		Z_PARAM_ZVAL(z_num_versions)
	ZEND_PARSE_PARAMETERS_END();

	cairo_pdf_get_versions(&versions, &num_versions);
	array_init_size(&list, num_versions > 0 ? (uint32_t) num_versions : 0);
	for (int i = 0; versions != NULL && i < num_versions; i++) {
		add_next_index_long(&list, versions[i]);
	}
	ZEND_TRY_ASSIGN_REF_ARR(z_versions, Z_ARR(list));
	phpcairo_set_long(z_num_versions, num_versions);
}

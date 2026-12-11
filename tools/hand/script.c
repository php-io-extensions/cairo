ZEND_FUNCTION(cairo_script_create_for_stream)
{
	zval *closure;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	phpcairo_rec *rec;
	cairo_device_t *device;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_ZVAL(closure)
	ZEND_PARSE_PARAMETERS_END();

	rec = phpcairo_stream_rec(&fci.function_name, closure);
	device = cairo_script_create_for_stream(phpcairo_write_trampoline, rec);
	phpcairo_device_keep(device, rec);
	phpcairo_adopt(return_value, device, phpcairo_ce_cairo_device_t);
}

ZEND_FUNCTION(cairo_script_write_comment)
{
	zval *z_script;
	zend_string *comment;
	zend_long len;
	cairo_device_t *script;
	char *pad = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_script, phpcairo_ce_cairo_device_t)
		Z_PARAM_STR(comment)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	script = phpcairo_live(z_script, 1);
	if (script == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_script_write_comment(script, phpcairo_bytes_in(comment, (int) len, &pad), (int) len);
	if (pad != NULL) {
		efree(pad);
	}
}

/* cairo-script.h: script devices and surfaces. */

#include "runtime.h"
#include "cairo-script.h"
#include "../stubs/cairo_script_arginfo.h"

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

ZEND_FUNCTION(cairo_script_create)
{
	zend_string *filename = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR_OR_NULL(filename)
	ZEND_PARSE_PARAMETERS_END();

	if (filename != NULL && php_check_open_basedir(ZSTR_VAL(filename))) {
		RETURN_NULL();
	}
	cairo_device_t *result = cairo_script_create(filename != NULL ? ZSTR_VAL(filename) : NULL);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_device_t);
}

ZEND_FUNCTION(cairo_script_set_mode)
{
	zval *z_script;
	cairo_device_t *script;
	zend_long mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_script, phpcairo_ce_cairo_device_t)
		Z_PARAM_LONG(mode)
	ZEND_PARSE_PARAMETERS_END();

	script = phpcairo_live(z_script, 1);
	if (script == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_script_set_mode(script, (cairo_script_mode_t) mode);
}

ZEND_FUNCTION(cairo_script_get_mode)
{
	zval *z_script;
	cairo_device_t *script;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_script, phpcairo_ce_cairo_device_t)
	ZEND_PARSE_PARAMETERS_END();

	script = phpcairo_live(z_script, 1);
	if (script == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_script_get_mode(script);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_script_surface_create)
{
	zval *z_script;
	cairo_device_t *script;
	zend_long content;
	double width;
	double height;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_script, phpcairo_ce_cairo_device_t)
		Z_PARAM_LONG(content)
		Z_PARAM_DOUBLE(width)
		Z_PARAM_DOUBLE(height)
	ZEND_PARSE_PARAMETERS_END();

	script = phpcairo_live(z_script, 1);
	if (script == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_script_surface_create(script, (cairo_content_t) content, width, height);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_script_surface_create_for_target)
{
	zval *z_script;
	cairo_device_t *script;
	zval *z_target;
	cairo_surface_t *target;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_script, phpcairo_ce_cairo_device_t)
		Z_PARAM_OBJECT_OF_CLASS(z_target, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	script = phpcairo_live(z_script, 1);
	if (script == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	target = phpcairo_live(z_target, 2);
	if (target == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_script_surface_create_for_target(script, target);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_script_from_recording_surface)
{
	zval *z_script;
	cairo_device_t *script;
	zval *z_recording_surface;
	cairo_surface_t *recording_surface;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_script, phpcairo_ce_cairo_device_t)
		Z_PARAM_OBJECT_OF_CLASS(z_recording_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	script = phpcairo_live(z_script, 1);
	if (script == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	recording_surface = phpcairo_live(z_recording_surface, 2);
	if (recording_surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_script_from_recording_surface(script, recording_surface);
	RETVAL_LONG(result);
}

void phpcairo_register_script(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

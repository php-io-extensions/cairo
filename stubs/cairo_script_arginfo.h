/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 5fd3bb7b070a5b514866f9042ca48c398291661b */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_script_create_for_stream, 0, 2, cairo_device_t, 1)
	ZEND_ARG_TYPE_INFO(0, write_func, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_script_write_comment, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, script, cairo_device_t, 0)
	ZEND_ARG_TYPE_INFO(0, comment, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_script_create, 0, 1, cairo_device_t, 1)
	ZEND_ARG_TYPE_INFO(0, filename, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_script_set_mode, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, script, cairo_device_t, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_script_get_mode, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, script, cairo_device_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_script_surface_create, 0, 4, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, script, cairo_device_t, 0)
	ZEND_ARG_TYPE_INFO(0, content, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_script_surface_create_for_target, 0, 2, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, script, cairo_device_t, 0)
	ZEND_ARG_OBJ_INFO(0, target, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_script_from_recording_surface, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, script, cairo_device_t, 0)
	ZEND_ARG_OBJ_INFO(0, recording_surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_script_create_for_stream);
ZEND_FUNCTION(cairo_script_write_comment);
ZEND_FUNCTION(cairo_script_create);
ZEND_FUNCTION(cairo_script_set_mode);
ZEND_FUNCTION(cairo_script_get_mode);
ZEND_FUNCTION(cairo_script_surface_create);
ZEND_FUNCTION(cairo_script_surface_create_for_target);
ZEND_FUNCTION(cairo_script_from_recording_surface);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_script_create_for_stream, arginfo_cairo_script_create_for_stream)
	ZEND_FE(cairo_script_write_comment, arginfo_cairo_script_write_comment)
	ZEND_FE(cairo_script_create, arginfo_cairo_script_create)
	ZEND_FE(cairo_script_set_mode, arginfo_cairo_script_set_mode)
	ZEND_FE(cairo_script_get_mode, arginfo_cairo_script_get_mode)
	ZEND_FE(cairo_script_surface_create, arginfo_cairo_script_surface_create)
	ZEND_FE(cairo_script_surface_create_for_target, arginfo_cairo_script_surface_create_for_target)
	ZEND_FE(cairo_script_from_recording_surface, arginfo_cairo_script_from_recording_surface)
	ZEND_FE_END
};

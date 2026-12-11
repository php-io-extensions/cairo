/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 5af946b07a343a292f4a825d2bb1903079abee39 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_version, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_version_string, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_debug_reset_static_data, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_version);
ZEND_FUNCTION(cairo_version_string);
ZEND_FUNCTION(cairo_debug_reset_static_data);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_version, arginfo_cairo_version)
	ZEND_FE(cairo_version_string, arginfo_cairo_version_string)
	ZEND_FE(cairo_debug_reset_static_data, arginfo_cairo_debug_reset_static_data)
	ZEND_FE_END
};

static void register_cairo_version_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("CAIRO_VERSION_MAJOR", CAIRO_VERSION_MAJOR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("CAIRO_VERSION_MINOR", CAIRO_VERSION_MINOR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("CAIRO_VERSION_MICRO", CAIRO_VERSION_MICRO, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("CAIRO_VERSION", CAIRO_VERSION, CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("CAIRO_VERSION_STRING", CAIRO_VERSION_STRING, CONST_PERSISTENT);
}

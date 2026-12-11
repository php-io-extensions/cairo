#include "runtime.h"
#include "../stubs/cairo_version_arginfo.h"

ZEND_FUNCTION(cairo_version)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(cairo_version());
}

ZEND_FUNCTION(cairo_version_string)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_STRING(cairo_version_string());
}

ZEND_FUNCTION(cairo_debug_reset_static_data)
{
	ZEND_PARSE_PARAMETERS_NONE();

	cairo_debug_reset_static_data();
}

void phpcairo_register_version(int module_number)
{
	register_cairo_version_symbols(module_number);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

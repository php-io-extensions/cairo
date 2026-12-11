/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: d55ddddfb85d542b68b99a3a9834102dbb3945aa */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_svg_surface_create_for_stream, 0, 4, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, write_func, IS_CALLABLE, 1)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, width_in_points, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height_in_points, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_svg_get_versions, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(1, versions, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, num_versions, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_svg_surface_create, 0, 3, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, filename, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, width_in_points, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height_in_points, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_svg_surface_restrict_to_version, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_svg_version_to_string, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_svg_surface_set_document_unit, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, unit, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_svg_surface_get_document_unit, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_svg_surface_create_for_stream);
ZEND_FUNCTION(cairo_svg_get_versions);
ZEND_FUNCTION(cairo_svg_surface_create);
ZEND_FUNCTION(cairo_svg_surface_restrict_to_version);
ZEND_FUNCTION(cairo_svg_version_to_string);
ZEND_FUNCTION(cairo_svg_surface_set_document_unit);
ZEND_FUNCTION(cairo_svg_surface_get_document_unit);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_svg_surface_create_for_stream, arginfo_cairo_svg_surface_create_for_stream)
	ZEND_FE(cairo_svg_get_versions, arginfo_cairo_svg_get_versions)
	ZEND_FE(cairo_svg_surface_create, arginfo_cairo_svg_surface_create)
	ZEND_FE(cairo_svg_surface_restrict_to_version, arginfo_cairo_svg_surface_restrict_to_version)
	ZEND_FE(cairo_svg_version_to_string, arginfo_cairo_svg_version_to_string)
	ZEND_FE(cairo_svg_surface_set_document_unit, arginfo_cairo_svg_surface_set_document_unit)
	ZEND_FE(cairo_svg_surface_get_document_unit, arginfo_cairo_svg_surface_get_document_unit)
	ZEND_FE_END
};

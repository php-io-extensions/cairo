/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 6a11b428eb283ccae20164b0d1093d0ede13a140 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pdf_surface_create_for_stream, 0, 4, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, write_func, IS_CALLABLE, 1)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, width_in_points, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height_in_points, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_get_versions, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(1, versions, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, num_versions, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pdf_surface_create, 0, 3, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, filename, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, width_in_points, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height_in_points, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_surface_restrict_to_version, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_version_to_string, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_surface_set_size, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, width_in_points, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height_in_points, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_surface_add_outline, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, parent_id, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, utf8, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, link_attribs, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, flags, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_surface_set_metadata, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, metadata, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, utf8, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_surface_set_custom_metadata, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_surface_set_page_label, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, utf8, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pdf_surface_set_thumbnail_size, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_pdf_surface_create_for_stream);
ZEND_FUNCTION(cairo_pdf_get_versions);
ZEND_FUNCTION(cairo_pdf_surface_create);
ZEND_FUNCTION(cairo_pdf_surface_restrict_to_version);
ZEND_FUNCTION(cairo_pdf_version_to_string);
ZEND_FUNCTION(cairo_pdf_surface_set_size);
ZEND_FUNCTION(cairo_pdf_surface_add_outline);
ZEND_FUNCTION(cairo_pdf_surface_set_metadata);
ZEND_FUNCTION(cairo_pdf_surface_set_custom_metadata);
ZEND_FUNCTION(cairo_pdf_surface_set_page_label);
ZEND_FUNCTION(cairo_pdf_surface_set_thumbnail_size);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_pdf_surface_create_for_stream, arginfo_cairo_pdf_surface_create_for_stream)
	ZEND_FE(cairo_pdf_get_versions, arginfo_cairo_pdf_get_versions)
	ZEND_FE(cairo_pdf_surface_create, arginfo_cairo_pdf_surface_create)
	ZEND_FE(cairo_pdf_surface_restrict_to_version, arginfo_cairo_pdf_surface_restrict_to_version)
	ZEND_FE(cairo_pdf_version_to_string, arginfo_cairo_pdf_version_to_string)
	ZEND_FE(cairo_pdf_surface_set_size, arginfo_cairo_pdf_surface_set_size)
	ZEND_FE(cairo_pdf_surface_add_outline, arginfo_cairo_pdf_surface_add_outline)
	ZEND_FE(cairo_pdf_surface_set_metadata, arginfo_cairo_pdf_surface_set_metadata)
	ZEND_FE(cairo_pdf_surface_set_custom_metadata, arginfo_cairo_pdf_surface_set_custom_metadata)
	ZEND_FE(cairo_pdf_surface_set_page_label, arginfo_cairo_pdf_surface_set_page_label)
	ZEND_FE(cairo_pdf_surface_set_thumbnail_size, arginfo_cairo_pdf_surface_set_thumbnail_size)
	ZEND_FE_END
};

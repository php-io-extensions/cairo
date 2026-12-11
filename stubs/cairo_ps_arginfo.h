/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: e80617a8b9dcace5520b1d241820f9093e4c6259 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_ps_surface_create_for_stream, 0, 4, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, write_func, IS_CALLABLE, 1)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, width_in_points, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height_in_points, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ps_get_levels, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(1, levels, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, num_levels, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_ps_surface_create, 0, 3, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, filename, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, width_in_points, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height_in_points, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ps_surface_restrict_to_level, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, level, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ps_level_to_string, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, level, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ps_surface_set_eps, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, eps, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ps_surface_get_eps, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ps_surface_set_size, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, width_in_points, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height_in_points, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ps_surface_dsc_comment, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, comment, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ps_surface_dsc_begin_setup, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_ps_surface_dsc_begin_page_setup arginfo_cairo_ps_surface_dsc_begin_setup

ZEND_FUNCTION(cairo_ps_surface_create_for_stream);
ZEND_FUNCTION(cairo_ps_get_levels);
ZEND_FUNCTION(cairo_ps_surface_create);
ZEND_FUNCTION(cairo_ps_surface_restrict_to_level);
ZEND_FUNCTION(cairo_ps_level_to_string);
ZEND_FUNCTION(cairo_ps_surface_set_eps);
ZEND_FUNCTION(cairo_ps_surface_get_eps);
ZEND_FUNCTION(cairo_ps_surface_set_size);
ZEND_FUNCTION(cairo_ps_surface_dsc_comment);
ZEND_FUNCTION(cairo_ps_surface_dsc_begin_setup);
ZEND_FUNCTION(cairo_ps_surface_dsc_begin_page_setup);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_ps_surface_create_for_stream, arginfo_cairo_ps_surface_create_for_stream)
	ZEND_FE(cairo_ps_get_levels, arginfo_cairo_ps_get_levels)
	ZEND_FE(cairo_ps_surface_create, arginfo_cairo_ps_surface_create)
	ZEND_FE(cairo_ps_surface_restrict_to_level, arginfo_cairo_ps_surface_restrict_to_level)
	ZEND_FE(cairo_ps_level_to_string, arginfo_cairo_ps_level_to_string)
	ZEND_FE(cairo_ps_surface_set_eps, arginfo_cairo_ps_surface_set_eps)
	ZEND_FE(cairo_ps_surface_get_eps, arginfo_cairo_ps_surface_get_eps)
	ZEND_FE(cairo_ps_surface_set_size, arginfo_cairo_ps_surface_set_size)
	ZEND_FE(cairo_ps_surface_dsc_comment, arginfo_cairo_ps_surface_dsc_comment)
	ZEND_FE(cairo_ps_surface_dsc_begin_setup, arginfo_cairo_ps_surface_dsc_begin_setup)
	ZEND_FE(cairo_ps_surface_dsc_begin_page_setup, arginfo_cairo_ps_surface_dsc_begin_page_setup)
	ZEND_FE_END
};

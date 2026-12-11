/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: bafb32c06e419e4b88605ecc5761352330628e6c */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_tee_surface_create, 0, 1, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, primary, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_tee_surface_add, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, abstract_surface, cairo_surface_t, 0)
	ZEND_ARG_OBJ_INFO(0, target, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_tee_surface_remove arginfo_cairo_tee_surface_add

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_tee_surface_index, 0, 2, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, abstract_surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_tee_surface_create);
ZEND_FUNCTION(cairo_tee_surface_add);
ZEND_FUNCTION(cairo_tee_surface_remove);
ZEND_FUNCTION(cairo_tee_surface_index);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_tee_surface_create, arginfo_cairo_tee_surface_create)
	ZEND_FE(cairo_tee_surface_add, arginfo_cairo_tee_surface_add)
	ZEND_FE(cairo_tee_surface_remove, arginfo_cairo_tee_surface_remove)
	ZEND_FE(cairo_tee_surface_index, arginfo_cairo_tee_surface_index)
	ZEND_FE_END
};

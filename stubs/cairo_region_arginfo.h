/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 2255de844a48d9f8080f6260db1c0fcd93a64847 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_region_create_rectangles, 0, 2, cairo_region_t, 1)
	ZEND_ARG_TYPE_MASK(0, rects, MAY_BE_ARRAY|MAY_BE_LONG, NULL)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_get_rectangle, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
	ZEND_ARG_TYPE_INFO(0, nth, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, rectangle, cairo_rectangle_int_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_region_create, 0, 0, cairo_region_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_region_create_rectangle, 0, 1, cairo_region_t, 1)
	ZEND_ARG_OBJ_INFO(0, rectangle, cairo_rectangle_int_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_region_copy, 0, 1, cairo_region_t, 1)
	ZEND_ARG_OBJ_INFO(0, original, cairo_region_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_region_reference, 0, 1, cairo_region_t, 1)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_equal, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, a, cairo_region_t, 0)
	ZEND_ARG_OBJ_INFO(0, b, cairo_region_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_status, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_get_extents, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_rectangle_int_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_region_num_rectangles arginfo_cairo_region_status

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_is_empty, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_contains_rectangle, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
	ZEND_ARG_OBJ_INFO(0, rectangle, cairo_rectangle_int_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_contains_point, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_translate, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, region, cairo_region_t, 0)
	ZEND_ARG_TYPE_INFO(0, dx, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dy, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_subtract, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dst, cairo_region_t, 0)
	ZEND_ARG_OBJ_INFO(0, other, cairo_region_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_region_subtract_rectangle, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dst, cairo_region_t, 0)
	ZEND_ARG_OBJ_INFO(0, rectangle, cairo_rectangle_int_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_region_intersect arginfo_cairo_region_subtract

#define arginfo_cairo_region_intersect_rectangle arginfo_cairo_region_subtract_rectangle

#define arginfo_cairo_region_union arginfo_cairo_region_subtract

#define arginfo_cairo_region_union_rectangle arginfo_cairo_region_subtract_rectangle

#define arginfo_cairo_region_xor arginfo_cairo_region_subtract

#define arginfo_cairo_region_xor_rectangle arginfo_cairo_region_subtract_rectangle

ZEND_FUNCTION(cairo_region_destroy);
ZEND_FUNCTION(cairo_region_create_rectangles);
ZEND_FUNCTION(cairo_region_get_rectangle);
ZEND_FUNCTION(cairo_region_create);
ZEND_FUNCTION(cairo_region_create_rectangle);
ZEND_FUNCTION(cairo_region_copy);
ZEND_FUNCTION(cairo_region_reference);
ZEND_FUNCTION(cairo_region_equal);
ZEND_FUNCTION(cairo_region_status);
ZEND_FUNCTION(cairo_region_get_extents);
ZEND_FUNCTION(cairo_region_num_rectangles);
ZEND_FUNCTION(cairo_region_is_empty);
ZEND_FUNCTION(cairo_region_contains_rectangle);
ZEND_FUNCTION(cairo_region_contains_point);
ZEND_FUNCTION(cairo_region_translate);
ZEND_FUNCTION(cairo_region_subtract);
ZEND_FUNCTION(cairo_region_subtract_rectangle);
ZEND_FUNCTION(cairo_region_intersect);
ZEND_FUNCTION(cairo_region_intersect_rectangle);
ZEND_FUNCTION(cairo_region_union);
ZEND_FUNCTION(cairo_region_union_rectangle);
ZEND_FUNCTION(cairo_region_xor);
ZEND_FUNCTION(cairo_region_xor_rectangle);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_region_destroy, arginfo_cairo_region_destroy)
	ZEND_FE(cairo_region_create_rectangles, arginfo_cairo_region_create_rectangles)
	ZEND_FE(cairo_region_get_rectangle, arginfo_cairo_region_get_rectangle)
	ZEND_FE(cairo_region_create, arginfo_cairo_region_create)
	ZEND_FE(cairo_region_create_rectangle, arginfo_cairo_region_create_rectangle)
	ZEND_FE(cairo_region_copy, arginfo_cairo_region_copy)
	ZEND_FE(cairo_region_reference, arginfo_cairo_region_reference)
	ZEND_FE(cairo_region_equal, arginfo_cairo_region_equal)
	ZEND_FE(cairo_region_status, arginfo_cairo_region_status)
	ZEND_FE(cairo_region_get_extents, arginfo_cairo_region_get_extents)
	ZEND_FE(cairo_region_num_rectangles, arginfo_cairo_region_num_rectangles)
	ZEND_FE(cairo_region_is_empty, arginfo_cairo_region_is_empty)
	ZEND_FE(cairo_region_contains_rectangle, arginfo_cairo_region_contains_rectangle)
	ZEND_FE(cairo_region_contains_point, arginfo_cairo_region_contains_point)
	ZEND_FE(cairo_region_translate, arginfo_cairo_region_translate)
	ZEND_FE(cairo_region_subtract, arginfo_cairo_region_subtract)
	ZEND_FE(cairo_region_subtract_rectangle, arginfo_cairo_region_subtract_rectangle)
	ZEND_FE(cairo_region_intersect, arginfo_cairo_region_intersect)
	ZEND_FE(cairo_region_intersect_rectangle, arginfo_cairo_region_intersect_rectangle)
	ZEND_FE(cairo_region_union, arginfo_cairo_region_union)
	ZEND_FE(cairo_region_union_rectangle, arginfo_cairo_region_union_rectangle)
	ZEND_FE(cairo_region_xor, arginfo_cairo_region_xor)
	ZEND_FE(cairo_region_xor_rectangle, arginfo_cairo_region_xor_rectangle)
	ZEND_FE_END
};

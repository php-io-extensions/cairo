/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 59f62caa085840602fbedf283b02b00f71b80f50 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_init, 0, 7, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(0, xx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, yx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, xy, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, yy, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, x0, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_init_identity, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_init_translate, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(0, tx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_init_scale, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(0, sx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, sy, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_init_rotate, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(0, radians, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_matrix_translate arginfo_cairo_matrix_init_translate

#define arginfo_cairo_matrix_scale arginfo_cairo_matrix_init_scale

#define arginfo_cairo_matrix_rotate arginfo_cairo_matrix_init_rotate

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_invert, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_multiply, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, result, cairo_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, a, cairo_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, b, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_transform_distance, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(1, dx, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, dy, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_matrix_transform_point, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(1, x, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_matrix_init);
ZEND_FUNCTION(cairo_matrix_init_identity);
ZEND_FUNCTION(cairo_matrix_init_translate);
ZEND_FUNCTION(cairo_matrix_init_scale);
ZEND_FUNCTION(cairo_matrix_init_rotate);
ZEND_FUNCTION(cairo_matrix_translate);
ZEND_FUNCTION(cairo_matrix_scale);
ZEND_FUNCTION(cairo_matrix_rotate);
ZEND_FUNCTION(cairo_matrix_invert);
ZEND_FUNCTION(cairo_matrix_multiply);
ZEND_FUNCTION(cairo_matrix_transform_distance);
ZEND_FUNCTION(cairo_matrix_transform_point);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_matrix_init, arginfo_cairo_matrix_init)
	ZEND_FE(cairo_matrix_init_identity, arginfo_cairo_matrix_init_identity)
	ZEND_FE(cairo_matrix_init_translate, arginfo_cairo_matrix_init_translate)
	ZEND_FE(cairo_matrix_init_scale, arginfo_cairo_matrix_init_scale)
	ZEND_FE(cairo_matrix_init_rotate, arginfo_cairo_matrix_init_rotate)
	ZEND_FE(cairo_matrix_translate, arginfo_cairo_matrix_translate)
	ZEND_FE(cairo_matrix_scale, arginfo_cairo_matrix_scale)
	ZEND_FE(cairo_matrix_rotate, arginfo_cairo_matrix_rotate)
	ZEND_FE(cairo_matrix_invert, arginfo_cairo_matrix_invert)
	ZEND_FE(cairo_matrix_multiply, arginfo_cairo_matrix_multiply)
	ZEND_FE(cairo_matrix_transform_distance, arginfo_cairo_matrix_transform_distance)
	ZEND_FE(cairo_matrix_transform_point, arginfo_cairo_matrix_transform_point)
	ZEND_FE_END
};

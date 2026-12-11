/* cairo.h: cairo_matrix_t. */

#include "runtime.h"
#include "../stubs/cairo_matrix_arginfo.h"

ZEND_FUNCTION(cairo_matrix_init)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	double xx;
	double yx;
	double xy;
	double yy;
	double x0;
	double y0;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_DOUBLE(xx)
		Z_PARAM_DOUBLE(yx)
		Z_PARAM_DOUBLE(xy)
		Z_PARAM_DOUBLE(yy)
		Z_PARAM_DOUBLE(x0)
		Z_PARAM_DOUBLE(y0)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_matrix_init(&matrix, xx, yx, xy, yy, x0, y0);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_matrix_init_identity)
{
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_matrix_init_identity(&matrix);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_matrix_init_translate)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	double tx;
	double ty;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_DOUBLE(tx)
		Z_PARAM_DOUBLE(ty)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_matrix_init_translate(&matrix, tx, ty);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_matrix_init_scale)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	double sx;
	double sy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_DOUBLE(sx)
		Z_PARAM_DOUBLE(sy)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_matrix_init_scale(&matrix, sx, sy);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_matrix_init_rotate)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	double radians;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_DOUBLE(radians)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_matrix_init_rotate(&matrix, radians);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_matrix_translate)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	double tx;
	double ty;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_DOUBLE(tx)
		Z_PARAM_DOUBLE(ty)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_matrix_translate(&matrix, tx, ty);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_matrix_scale)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	double sx;
	double sy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_DOUBLE(sx)
		Z_PARAM_DOUBLE(sy)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_matrix_scale(&matrix, sx, sy);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_matrix_rotate)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	double radians;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_DOUBLE(radians)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_matrix_rotate(&matrix, radians);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_matrix_invert)
{
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_matrix_invert(&matrix);
	phpcairo_matrix_out(z_matrix, &matrix);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_matrix_multiply)
{
	zval *z_result;
	cairo_matrix_t result;
	zval *z_a;
	cairo_matrix_t a;
	zval *z_b;
	cairo_matrix_t b;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_result, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(z_a, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(z_b, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_result, &result)) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_a, &a)) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_b, &b)) {
		RETURN_THROWS();
	}
	cairo_matrix_multiply(&result, &a, &b);
	phpcairo_matrix_out(z_result, &result);
}

ZEND_FUNCTION(cairo_matrix_transform_distance)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	zval *z_dx;
	double dx;
	zval *z_dy;
	double dy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_ZVAL(z_dx)
		Z_PARAM_ZVAL(z_dy)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	dx = phpcairo_get_double(z_dx);
	dy = phpcairo_get_double(z_dy);
	cairo_matrix_transform_distance(&matrix, &dx, &dy);
	phpcairo_set_double(z_dx, dx);
	phpcairo_set_double(z_dy, dy);
}

ZEND_FUNCTION(cairo_matrix_transform_point)
{
	zval *z_matrix;
	cairo_matrix_t matrix;
	zval *z_x;
	double x;
	zval *z_y;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_ZVAL(z_x)
		Z_PARAM_ZVAL(z_y)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	x = phpcairo_get_double(z_x);
	y = phpcairo_get_double(z_y);
	cairo_matrix_transform_point(&matrix, &x, &y);
	phpcairo_set_double(z_x, x);
	phpcairo_set_double(z_y, y);
}

void phpcairo_register_matrix(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

/* cairo.h: cairo_region_t. */

#include "runtime.h"
#include "../stubs/cairo_region_arginfo.h"

ZEND_FUNCTION(cairo_region_destroy)
{
	zval *z_region;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_region);
}

ZEND_FUNCTION(cairo_region_create_rectangles)
{
	zval *z_rects;
	zend_long count;
	cairo_rectangle_int_t *rects;
	bool owned;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(z_rects)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_rectangles_int_in(z_rects, (int) count, 1, &rects, &owned)) {
		RETURN_THROWS();
	}
	phpcairo_adopt(return_value, cairo_region_create_rectangles(rects, (int) count), phpcairo_ce_cairo_region_t);
	if (owned) {
		efree(rects);
	}
}

ZEND_FUNCTION(cairo_region_get_rectangle)
{
	zval *z_region, *z_rectangle;
	zend_long nth;
	cairo_region_t *region;
	cairo_rectangle_int_t rectangle;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
		Z_PARAM_LONG(nth)
		Z_PARAM_OBJECT_OF_CLASS(z_rectangle, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_live(z_region, 1);
	if ((region == NULL && EG(exception) != NULL) || !phpcairo_rectangle_int_in(z_rectangle, &rectangle)) {
		RETURN_THROWS();
	}
	/* cairo indexes pixman's box array with nth unchecked (cairo-region.c:476) unless the region is in error. */
	if (!PHPCAIRO_PROBE_OFF("cairo-region-nth") && cairo_region_status(region) == CAIRO_STATUS_SUCCESS
		&& ((int) nth < 0 || (int) nth >= cairo_region_num_rectangles(region))) {
		zend_argument_value_error(2, "must be between 0 and %d, the region's rectangles less one", cairo_region_num_rectangles(region) - 1); /* binding:cairo-region-nth */
		RETURN_THROWS();
	}
	cairo_region_get_rectangle(region, (int) nth, &rectangle);
	phpcairo_rectangle_int_out(z_rectangle, &rectangle);
}

ZEND_FUNCTION(cairo_region_create)
{
	ZEND_PARSE_PARAMETERS_NONE();

	cairo_region_t *result = cairo_region_create();
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_region_t);
}

ZEND_FUNCTION(cairo_region_create_rectangle)
{
	zval *z_rectangle;
	cairo_rectangle_int_t rectangle;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_rectangle, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcairo_rectangle_int_in(z_rectangle, &rectangle)) {
		RETURN_THROWS();
	}
	cairo_region_t *result = cairo_region_create_rectangle(&rectangle);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_region_t);
}

ZEND_FUNCTION(cairo_region_copy)
{
	zval *z_original;
	cairo_region_t *original;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_original, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	original = phpcairo_ptr(z_original);
	cairo_region_t *result = cairo_region_copy(original);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_region_t);
}

ZEND_FUNCTION(cairo_region_reference)
{
	zval *z_region;
	cairo_region_t *region;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_ptr(z_region);
	cairo_region_t *result = cairo_region_reference(region);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_region_t);
}

ZEND_FUNCTION(cairo_region_equal)
{
	zval *z_a;
	cairo_region_t *a;
	zval *z_b;
	cairo_region_t *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_a, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_b, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	a = phpcairo_ptr(z_a);
	b = phpcairo_ptr(z_b);
	bool result = cairo_region_equal(a, b);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_region_status)
{
	zval *z_region;
	cairo_region_t *region;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_live(z_region, 1);
	if (region == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_status(region);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_get_extents)
{
	zval *z_region;
	cairo_region_t *region;
	zval *z_extents;
	cairo_rectangle_int_t extents;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_extents, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_live(z_region, 1);
	if (region == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_rectangle_int_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	cairo_region_get_extents(region, &extents);
	phpcairo_rectangle_int_out(z_extents, &extents);
}

ZEND_FUNCTION(cairo_region_num_rectangles)
{
	zval *z_region;
	cairo_region_t *region;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_live(z_region, 1);
	if (region == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_num_rectangles(region);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_is_empty)
{
	zval *z_region;
	cairo_region_t *region;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_live(z_region, 1);
	if (region == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_region_is_empty(region);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_region_contains_rectangle)
{
	zval *z_region;
	cairo_region_t *region;
	zval *z_rectangle;
	cairo_rectangle_int_t rectangle;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_rectangle, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_live(z_region, 1);
	if (region == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_rectangle_int_in(z_rectangle, &rectangle)) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_contains_rectangle(region, &rectangle);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_contains_point)
{
	zval *z_region;
	cairo_region_t *region;
	zend_long x;
	zend_long y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_live(z_region, 1);
	if (region == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_region_contains_point(region, (int) x, (int) y);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_region_translate)
{
	zval *z_region;
	cairo_region_t *region;
	zend_long dx;
	zend_long dy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_region, phpcairo_ce_cairo_region_t)
		Z_PARAM_LONG(dx)
		Z_PARAM_LONG(dy)
	ZEND_PARSE_PARAMETERS_END();

	region = phpcairo_live(z_region, 1);
	if (region == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_region_translate(region, (int) dx, (int) dy);
}

ZEND_FUNCTION(cairo_region_subtract)
{
	zval *z_dst;
	cairo_region_t *dst;
	zval *z_other;
	cairo_region_t *other;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_dst, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_other, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	dst = phpcairo_live(z_dst, 1);
	if (dst == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	other = phpcairo_live(z_other, 2);
	if (other == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_subtract(dst, other);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_subtract_rectangle)
{
	zval *z_dst;
	cairo_region_t *dst;
	zval *z_rectangle;
	cairo_rectangle_int_t rectangle;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_dst, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_rectangle, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	dst = phpcairo_live(z_dst, 1);
	if (dst == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_rectangle_int_in(z_rectangle, &rectangle)) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_subtract_rectangle(dst, &rectangle);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_intersect)
{
	zval *z_dst;
	cairo_region_t *dst;
	zval *z_other;
	cairo_region_t *other;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_dst, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_other, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	dst = phpcairo_live(z_dst, 1);
	if (dst == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	other = phpcairo_live(z_other, 2);
	if (other == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_intersect(dst, other);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_intersect_rectangle)
{
	zval *z_dst;
	cairo_region_t *dst;
	zval *z_rectangle;
	cairo_rectangle_int_t rectangle;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_dst, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_rectangle, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	dst = phpcairo_live(z_dst, 1);
	if (dst == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_rectangle_int_in(z_rectangle, &rectangle)) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_intersect_rectangle(dst, &rectangle);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_union)
{
	zval *z_dst;
	cairo_region_t *dst;
	zval *z_other;
	cairo_region_t *other;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_dst, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_other, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	dst = phpcairo_live(z_dst, 1);
	if (dst == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	other = phpcairo_live(z_other, 2);
	if (other == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_union(dst, other);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_union_rectangle)
{
	zval *z_dst;
	cairo_region_t *dst;
	zval *z_rectangle;
	cairo_rectangle_int_t rectangle;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_dst, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_rectangle, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	dst = phpcairo_live(z_dst, 1);
	if (dst == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_rectangle_int_in(z_rectangle, &rectangle)) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_union_rectangle(dst, &rectangle);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_xor)
{
	zval *z_dst;
	cairo_region_t *dst;
	zval *z_other;
	cairo_region_t *other;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_dst, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_other, phpcairo_ce_cairo_region_t)
	ZEND_PARSE_PARAMETERS_END();

	dst = phpcairo_live(z_dst, 1);
	if (dst == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	other = phpcairo_live(z_other, 2);
	if (other == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_xor(dst, other);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_region_xor_rectangle)
{
	zval *z_dst;
	cairo_region_t *dst;
	zval *z_rectangle;
	cairo_rectangle_int_t rectangle;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_dst, phpcairo_ce_cairo_region_t)
		Z_PARAM_OBJECT_OF_CLASS(z_rectangle, phpcairo_ce_cairo_rectangle_int_t)
	ZEND_PARSE_PARAMETERS_END();

	dst = phpcairo_live(z_dst, 1);
	if (dst == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_rectangle_int_in(z_rectangle, &rectangle)) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_region_xor_rectangle(dst, &rectangle);
	RETVAL_LONG(result);
}

void phpcairo_register_region(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

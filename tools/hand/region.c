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

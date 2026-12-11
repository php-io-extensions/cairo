/** Drops the handle's reference; the handle then holds NULL. */
function cairo_region_destroy(cairo_region_t $region): void {}

/**
 * $rects: a list of cairo_rectangle_int_t ($count elements of it read, zero past the list) or the address of a
 * native array.
 */
function cairo_region_create_rectangles(array|int $rects, int $count): ?cairo_region_t {}

/** A ValueError when $nth is not a rectangle of a region without error: cairo indexes it unchecked. */
function cairo_region_get_rectangle(cairo_region_t $region, int $nth, cairo_rectangle_int_t $rectangle): void {}

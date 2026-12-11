<?php

/** @generate-function-entries */

/* cairo.h: cairo_region_t. */

/** Drops the handle's reference; the handle then holds NULL. */
function cairo_region_destroy(cairo_region_t $region): void {}

/**
 * $rects: a list of cairo_rectangle_int_t ($count elements of it read, zero past the list) or the address of a
 * native array.
 */
function cairo_region_create_rectangles(array|int $rects, int $count): ?cairo_region_t {}

/** A ValueError when $nth is not a rectangle of a region without error: cairo indexes it unchecked. */
function cairo_region_get_rectangle(cairo_region_t $region, int $nth, cairo_rectangle_int_t $rectangle): void {}

function cairo_region_create(): ?cairo_region_t {}

function cairo_region_create_rectangle(cairo_rectangle_int_t $rectangle): ?cairo_region_t {}

function cairo_region_copy(cairo_region_t $original): ?cairo_region_t {}

function cairo_region_reference(cairo_region_t $region): ?cairo_region_t {}

function cairo_region_equal(cairo_region_t $a, cairo_region_t $b): bool {}

function cairo_region_status(cairo_region_t $region): int {}

function cairo_region_get_extents(cairo_region_t $region, cairo_rectangle_int_t $extents): void {}

function cairo_region_num_rectangles(cairo_region_t $region): int {}

function cairo_region_is_empty(cairo_region_t $region): bool {}

function cairo_region_contains_rectangle(cairo_region_t $region, cairo_rectangle_int_t $rectangle): int {}

function cairo_region_contains_point(cairo_region_t $region, int $x, int $y): bool {}

function cairo_region_translate(cairo_region_t $region, int $dx, int $dy): void {}

function cairo_region_subtract(cairo_region_t $dst, cairo_region_t $other): int {}

function cairo_region_subtract_rectangle(cairo_region_t $dst, cairo_rectangle_int_t $rectangle): int {}

function cairo_region_intersect(cairo_region_t $dst, cairo_region_t $other): int {}

function cairo_region_intersect_rectangle(cairo_region_t $dst, cairo_rectangle_int_t $rectangle): int {}

function cairo_region_union(cairo_region_t $dst, cairo_region_t $other): int {}

function cairo_region_union_rectangle(cairo_region_t $dst, cairo_rectangle_int_t $rectangle): int {}

function cairo_region_xor(cairo_region_t $dst, cairo_region_t $other): int {}

function cairo_region_xor_rectangle(cairo_region_t $dst, cairo_rectangle_int_t $rectangle): int {}

<?php

/** @generate-function-entries */

/* cairo.h: cairo_matrix_t. */

function cairo_matrix_init(cairo_matrix_t $matrix, float $xx, float $yx, float $xy, float $yy, float $x0, float $y0): void {}

function cairo_matrix_init_identity(cairo_matrix_t $matrix): void {}

function cairo_matrix_init_translate(cairo_matrix_t $matrix, float $tx, float $ty): void {}

function cairo_matrix_init_scale(cairo_matrix_t $matrix, float $sx, float $sy): void {}

function cairo_matrix_init_rotate(cairo_matrix_t $matrix, float $radians): void {}

function cairo_matrix_translate(cairo_matrix_t $matrix, float $tx, float $ty): void {}

function cairo_matrix_scale(cairo_matrix_t $matrix, float $sx, float $sy): void {}

function cairo_matrix_rotate(cairo_matrix_t $matrix, float $radians): void {}

function cairo_matrix_invert(cairo_matrix_t $matrix): int {}

function cairo_matrix_multiply(cairo_matrix_t $result, cairo_matrix_t $a, cairo_matrix_t $b): void {}

function cairo_matrix_transform_distance(cairo_matrix_t $matrix, mixed &$dx, mixed &$dy): void {}

function cairo_matrix_transform_point(cairo_matrix_t $matrix, mixed &$x, mixed &$y): void {}

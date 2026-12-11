<?php

/** @generate-function-entries */

/* cairo.h: the drawing context, cairo_t, and its paths, clips, sources and state. */

/** Drops the handle's reference; the handle then holds NULL. */
function cairo_destroy(cairo_t $cr): void {}

/**
 * $user_data is kept under $key (the key object's address is the key; the object is held while the data is
 * set). $destroy is called with $user_data when cairo releases it. A null $user_data removes the data.
 */
function cairo_set_user_data(cairo_t $cr, cairo_user_data_key_t $key, mixed $user_data, ?callable $destroy): int {}

/** The value set under $key through cairo_set_user_data(), or null. */
function cairo_get_user_data(cairo_t $cr, cairo_user_data_key_t $key): mixed {}

/** $dashes: a list of floats, $num_dashes elements of it read, zero past the list. */
function cairo_set_dash(cairo_t $cr, array $dashes, int $num_dashes, float $offset): void {}

/** $dashes becomes the cairo_get_dash_count() dashes, as a list. */
function cairo_get_dash(cairo_t $cr, mixed &$dashes, mixed &$offset): void {}

/** The path cairo allocated; dropping the object frees it. */
function cairo_copy_path(cairo_t $cr): cairo_path_t {}

/** The path cairo allocated; dropping the object frees it. */
function cairo_copy_path_flat(cairo_t $cr): cairo_path_t {}

/** cairo reads the native path the object holds, not its properties. */
function cairo_append_path(cairo_t $cr, cairo_path_t $path): void {}

/** Frees the native path; the object then holds NULL. */
function cairo_path_destroy(cairo_path_t $path): void {}

/** The list cairo allocated; dropping the object frees it. */
function cairo_copy_clip_rectangle_list(cairo_t $cr): cairo_rectangle_list_t {}

/** Frees the native list; the object then holds NULL. */
function cairo_rectangle_list_destroy(cairo_rectangle_list_t $rectangle_list): void {}

/** $content is one of the three cairo_content_t values while the context is not in error. */
function cairo_push_group_with_content(cairo_t $cr, int $content): void {}

function cairo_create(cairo_surface_t $target): ?cairo_t {}

function cairo_reference(cairo_t $cr): ?cairo_t {}

function cairo_get_reference_count(cairo_t $cr): int {}

function cairo_save(cairo_t $cr): void {}

function cairo_restore(cairo_t $cr): void {}

function cairo_push_group(cairo_t $cr): void {}

function cairo_pop_group(cairo_t $cr): ?cairo_pattern_t {}

function cairo_pop_group_to_source(cairo_t $cr): void {}

function cairo_set_operator(cairo_t $cr, int $op): void {}

function cairo_set_source(cairo_t $cr, cairo_pattern_t $source): void {}

function cairo_set_source_rgb(cairo_t $cr, float $red, float $green, float $blue): void {}

function cairo_set_source_rgba(cairo_t $cr, float $red, float $green, float $blue, float $alpha): void {}

function cairo_set_source_surface(cairo_t $cr, cairo_surface_t $surface, float $x, float $y): void {}

function cairo_set_tolerance(cairo_t $cr, float $tolerance): void {}

function cairo_set_antialias(cairo_t $cr, int $antialias): void {}

function cairo_set_fill_rule(cairo_t $cr, int $fill_rule): void {}

function cairo_set_line_width(cairo_t $cr, float $width): void {}

function cairo_set_hairline(cairo_t $cr, bool $set_hairline): void {}

function cairo_set_line_cap(cairo_t $cr, int $line_cap): void {}

function cairo_set_line_join(cairo_t $cr, int $line_join): void {}

function cairo_set_miter_limit(cairo_t $cr, float $limit): void {}

function cairo_translate(cairo_t $cr, float $tx, float $ty): void {}

function cairo_scale(cairo_t $cr, float $sx, float $sy): void {}

function cairo_rotate(cairo_t $cr, float $angle): void {}

function cairo_transform(cairo_t $cr, cairo_matrix_t $matrix): void {}

function cairo_set_matrix(cairo_t $cr, cairo_matrix_t $matrix): void {}

function cairo_identity_matrix(cairo_t $cr): void {}

function cairo_user_to_device(cairo_t $cr, mixed &$x, mixed &$y): void {}

function cairo_user_to_device_distance(cairo_t $cr, mixed &$dx, mixed &$dy): void {}

function cairo_new_path(cairo_t $cr): void {}

function cairo_move_to(cairo_t $cr, float $x, float $y): void {}

function cairo_new_sub_path(cairo_t $cr): void {}

function cairo_line_to(cairo_t $cr, float $x, float $y): void {}

function cairo_curve_to(cairo_t $cr, float $x1, float $y1, float $x2, float $y2, float $x3, float $y3): void {}

function cairo_arc(cairo_t $cr, float $xc, float $yc, float $radius, float $angle1, float $angle2): void {}

function cairo_arc_negative(cairo_t $cr, float $xc, float $yc, float $radius, float $angle1, float $angle2): void {}

function cairo_rel_move_to(cairo_t $cr, float $dx, float $dy): void {}

function cairo_rel_line_to(cairo_t $cr, float $dx, float $dy): void {}

function cairo_rel_curve_to(cairo_t $cr, float $dx1, float $dy1, float $dx2, float $dy2, float $dx3, float $dy3): void {}

function cairo_rectangle(cairo_t $cr, float $x, float $y, float $width, float $height): void {}

function cairo_close_path(cairo_t $cr): void {}

function cairo_path_extents(cairo_t $cr, mixed &$x1, mixed &$y1, mixed &$x2, mixed &$y2): void {}

function cairo_paint(cairo_t $cr): void {}

function cairo_paint_with_alpha(cairo_t $cr, float $alpha): void {}

function cairo_mask(cairo_t $cr, cairo_pattern_t $pattern): void {}

function cairo_mask_surface(cairo_t $cr, cairo_surface_t $surface, float $surface_x, float $surface_y): void {}

function cairo_stroke(cairo_t $cr): void {}

function cairo_stroke_preserve(cairo_t $cr): void {}

function cairo_fill(cairo_t $cr): void {}

function cairo_fill_preserve(cairo_t $cr): void {}

function cairo_copy_page(cairo_t $cr): void {}

function cairo_show_page(cairo_t $cr): void {}

function cairo_in_stroke(cairo_t $cr, float $x, float $y): bool {}

function cairo_in_fill(cairo_t $cr, float $x, float $y): bool {}

function cairo_in_clip(cairo_t $cr, float $x, float $y): bool {}

function cairo_stroke_extents(cairo_t $cr, mixed &$x1, mixed &$y1, mixed &$x2, mixed &$y2): void {}

function cairo_fill_extents(cairo_t $cr, mixed &$x1, mixed &$y1, mixed &$x2, mixed &$y2): void {}

function cairo_reset_clip(cairo_t $cr): void {}

function cairo_clip(cairo_t $cr): void {}

function cairo_clip_preserve(cairo_t $cr): void {}

function cairo_clip_extents(cairo_t $cr, mixed &$x1, mixed &$y1, mixed &$x2, mixed &$y2): void {}

function cairo_tag_begin(cairo_t $cr, string $tag_name, ?string $attributes): void {}

function cairo_tag_end(cairo_t $cr, string $tag_name): void {}

function cairo_get_operator(cairo_t $cr): int {}

function cairo_get_source(cairo_t $cr): ?cairo_pattern_t {}

function cairo_get_tolerance(cairo_t $cr): float {}

function cairo_get_antialias(cairo_t $cr): int {}

function cairo_has_current_point(cairo_t $cr): bool {}

function cairo_get_current_point(cairo_t $cr, mixed &$x, mixed &$y): void {}

function cairo_get_fill_rule(cairo_t $cr): int {}

function cairo_get_line_width(cairo_t $cr): float {}

function cairo_get_hairline(cairo_t $cr): bool {}

function cairo_get_line_cap(cairo_t $cr): int {}

function cairo_get_line_join(cairo_t $cr): int {}

function cairo_get_miter_limit(cairo_t $cr): float {}

function cairo_get_dash_count(cairo_t $cr): int {}

function cairo_get_matrix(cairo_t $cr, cairo_matrix_t $matrix): void {}

function cairo_get_target(cairo_t $cr): ?cairo_surface_t {}

function cairo_get_group_target(cairo_t $cr): ?cairo_surface_t {}

function cairo_status(cairo_t $cr): int {}

function cairo_status_to_string(int $status): ?string {}

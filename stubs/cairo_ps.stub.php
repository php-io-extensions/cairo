<?php

/** @generate-function-entries */

/* cairo-ps.h: PostScript surfaces. */

/**
 * $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t, called on this thread until the
 * surface is finished; the surface keeps it and $closure. A null $write_func is C's NULL.
 */
function cairo_ps_surface_create_for_stream(?callable $write_func, mixed $closure, float $width_in_points, float $height_in_points): ?cairo_surface_t {}

/** $levels becomes the list of supported levels, $num_levels its length. */
function cairo_ps_get_levels(mixed &$levels, mixed &$num_levels): void {}

function cairo_ps_surface_create(?string $filename, float $width_in_points, float $height_in_points): ?cairo_surface_t {}

function cairo_ps_surface_restrict_to_level(cairo_surface_t $surface, int $level): void {}

function cairo_ps_level_to_string(int $level): ?string {}

function cairo_ps_surface_set_eps(cairo_surface_t $surface, bool $eps): void {}

function cairo_ps_surface_get_eps(cairo_surface_t $surface): bool {}

function cairo_ps_surface_set_size(cairo_surface_t $surface, float $width_in_points, float $height_in_points): void {}

function cairo_ps_surface_dsc_comment(cairo_surface_t $surface, ?string $comment): void {}

function cairo_ps_surface_dsc_begin_setup(cairo_surface_t $surface): void {}

function cairo_ps_surface_dsc_begin_page_setup(cairo_surface_t $surface): void {}

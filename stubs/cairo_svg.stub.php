<?php

/** @generate-function-entries */

/* cairo-svg.h: SVG surfaces. */

/**
 * $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t, called on this thread until the
 * surface is finished; the surface keeps it and $closure. A null $write_func is C's NULL.
 */
function cairo_svg_surface_create_for_stream(?callable $write_func, mixed $closure, float $width_in_points, float $height_in_points): ?cairo_surface_t {}

/** $versions becomes the list of supported versions, $num_versions its length. */
function cairo_svg_get_versions(mixed &$versions, mixed &$num_versions): void {}

function cairo_svg_surface_create(?string $filename, float $width_in_points, float $height_in_points): ?cairo_surface_t {}

function cairo_svg_surface_restrict_to_version(cairo_surface_t $surface, int $version): void {}

function cairo_svg_version_to_string(int $version): ?string {}

function cairo_svg_surface_set_document_unit(cairo_surface_t $surface, int $unit): void {}

function cairo_svg_surface_get_document_unit(cairo_surface_t $surface): int {}

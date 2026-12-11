<?php

/** @generate-function-entries */

/* cairo-pdf.h: PDF surfaces. */

/**
 * $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t, called on this thread until the
 * surface is finished; the surface keeps it and $closure. A null $write_func is C's NULL.
 */
function cairo_pdf_surface_create_for_stream(?callable $write_func, mixed $closure, float $width_in_points, float $height_in_points): ?cairo_surface_t {}

/** $versions becomes the list of supported versions, $num_versions its length. */
function cairo_pdf_get_versions(mixed &$versions, mixed &$num_versions): void {}

function cairo_pdf_surface_create(?string $filename, float $width_in_points, float $height_in_points): ?cairo_surface_t {}

function cairo_pdf_surface_restrict_to_version(cairo_surface_t $surface, int $version): void {}

function cairo_pdf_version_to_string(int $version): ?string {}

function cairo_pdf_surface_set_size(cairo_surface_t $surface, float $width_in_points, float $height_in_points): void {}

function cairo_pdf_surface_add_outline(cairo_surface_t $surface, int $parent_id, string $utf8, string $link_attribs, int $flags): int {}

function cairo_pdf_surface_set_metadata(cairo_surface_t $surface, int $metadata, ?string $utf8): void {}

function cairo_pdf_surface_set_custom_metadata(cairo_surface_t $surface, ?string $name, ?string $value): void {}

function cairo_pdf_surface_set_page_label(cairo_surface_t $surface, ?string $utf8): void {}

function cairo_pdf_surface_set_thumbnail_size(cairo_surface_t $surface, int $width, int $height): void {}

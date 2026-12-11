/**
 * $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t, called on this thread until the
 * surface is finished; the surface keeps it and $closure. A null $write_func is C's NULL.
 */
function cairo_svg_surface_create_for_stream(?callable $write_func, mixed $closure, float $width_in_points, float $height_in_points): ?cairo_surface_t {}

/** $versions becomes the list of supported versions, $num_versions its length. */
function cairo_svg_get_versions(mixed &$versions, mixed &$num_versions): void {}

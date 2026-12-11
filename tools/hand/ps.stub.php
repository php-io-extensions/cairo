/**
 * $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t, called on this thread until the
 * surface is finished; the surface keeps it and $closure. A null $write_func is C's NULL.
 */
function cairo_ps_surface_create_for_stream(?callable $write_func, mixed $closure, float $width_in_points, float $height_in_points): ?cairo_surface_t {}

/** $levels becomes the list of supported levels, $num_levels its length. */
function cairo_ps_get_levels(mixed &$levels, mixed &$num_levels): void {}

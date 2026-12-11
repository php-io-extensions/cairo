/** Drops the handle's reference; the handle then holds NULL. */
function cairo_pattern_destroy(cairo_pattern_t $pattern): void {}

/** As cairo_set_user_data(). */
function cairo_pattern_set_user_data(cairo_pattern_t $pattern, cairo_user_data_key_t $key, mixed $user_data, ?callable $destroy): int {}

/** As cairo_get_user_data(). */
function cairo_pattern_get_user_data(cairo_pattern_t $pattern, cairo_user_data_key_t $key): mixed {}

/** $surface becomes a handle on the pattern's surface (a reference of its own), or null. */
function cairo_pattern_get_surface(cairo_pattern_t $pattern, mixed &$surface): int {}

/** The path cairo allocated; dropping the object frees it. */
function cairo_mesh_pattern_get_path(cairo_pattern_t $pattern, int $patch_num): cairo_path_t {}

/**
 * A raster-source pattern whose callback data is $user_data. Its callables are called on this thread; the
 * handles they get are valid while they run. One that throws or cannot run (another thread, after request end)
 * gives cairo CAIRO_STATUS_USER_FONT_ERROR, or no surface from acquire. A copy cairo makes of the pattern takes
 * the data and callables it has at that moment.
 */
function cairo_pattern_create_raster_source(mixed $user_data, int $content, int $width, int $height): ?cairo_pattern_t {}

/** Sets the data a raster-source pattern made by this binding passes to its callables; other patterns are left as they are. */
function cairo_raster_source_pattern_set_callback_data(cairo_pattern_t $pattern, mixed $data): void {}

/** The callback data of a raster-source pattern made by this binding, or null. */
function cairo_raster_source_pattern_get_callback_data(cairo_pattern_t $pattern): mixed {}

/**
 * $acquire(cairo_pattern_t $pattern, mixed $callback_data, cairo_surface_t $target, cairo_rectangle_int_t $extents):
 * ?cairo_surface_t; $release(cairo_pattern_t $pattern, mixed $callback_data, cairo_surface_t $surface): void.
 * cairo holds the surface $acquire returns until after $release.
 */
function cairo_raster_source_pattern_set_acquire(cairo_pattern_t $pattern, ?callable $acquire, ?callable $release): void {}

/** $acquire and $release become the callables set through this binding, or null. */
function cairo_raster_source_pattern_get_acquire(cairo_pattern_t $pattern, mixed &$acquire, mixed &$release): void {}

/** $snapshot(cairo_pattern_t $pattern, mixed $callback_data): int, a cairo_status_t. */
function cairo_raster_source_pattern_set_snapshot(cairo_pattern_t $pattern, ?callable $snapshot): void {}

/** The callable set through this binding, or null. */
function cairo_raster_source_pattern_get_snapshot(cairo_pattern_t $pattern): ?callable {}

/** $copy(cairo_pattern_t $pattern, mixed $callback_data, cairo_pattern_t $other): int, a cairo_status_t. */
function cairo_raster_source_pattern_set_copy(cairo_pattern_t $pattern, ?callable $copy): void {}

/** The callable set through this binding, or null. */
function cairo_raster_source_pattern_get_copy(cairo_pattern_t $pattern): ?callable {}

/** $finish(cairo_pattern_t $pattern, mixed $callback_data): void. */
function cairo_raster_source_pattern_set_finish(cairo_pattern_t $pattern, ?callable $finish): void {}

/** The callable set through this binding, or null. */
function cairo_raster_source_pattern_get_finish(cairo_pattern_t $pattern): ?callable {}

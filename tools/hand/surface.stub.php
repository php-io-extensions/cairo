/** Drops the handle's reference; the handle then holds NULL. */
function cairo_surface_destroy(cairo_surface_t $surface): void {}

/** Drops the handle's reference; the handle then holds NULL. */
function cairo_device_destroy(cairo_device_t $device): void {}

/** As cairo_set_user_data(). */
function cairo_surface_set_user_data(cairo_surface_t $surface, cairo_user_data_key_t $key, mixed $user_data, ?callable $destroy): int {}

/** As cairo_get_user_data(). */
function cairo_surface_get_user_data(cairo_surface_t $surface, cairo_user_data_key_t $key): mixed {}

/** As cairo_set_user_data(). */
function cairo_device_set_user_data(cairo_device_t $device, cairo_user_data_key_t $key, mixed $user_data, ?callable $destroy): int {}

/** As cairo_get_user_data(). */
function cairo_device_get_user_data(cairo_device_t $device, cairo_user_data_key_t $key): mixed {}

/**
 * $func(cairo_surface_t $observer, cairo_surface_t $target, mixed $data): void, called on this thread. The
 * handles are valid while it runs. The observer keeps $func and $data until it is destroyed.
 */
function cairo_surface_observer_add_paint_callback(cairo_surface_t $abstract_surface, callable $func, mixed $data): int {}

/** As cairo_surface_observer_add_paint_callback(). */
function cairo_surface_observer_add_mask_callback(cairo_surface_t $abstract_surface, callable $func, mixed $data): int {}

/** As cairo_surface_observer_add_paint_callback(). */
function cairo_surface_observer_add_fill_callback(cairo_surface_t $abstract_surface, callable $func, mixed $data): int {}

/** As cairo_surface_observer_add_paint_callback(). */
function cairo_surface_observer_add_stroke_callback(cairo_surface_t $abstract_surface, callable $func, mixed $data): int {}

/** As cairo_surface_observer_add_paint_callback(). */
function cairo_surface_observer_add_glyphs_callback(cairo_surface_t $abstract_surface, callable $func, mixed $data): int {}

/** As cairo_surface_observer_add_paint_callback(). */
function cairo_surface_observer_add_flush_callback(cairo_surface_t $abstract_surface, callable $func, mixed $data): int {}

/** As cairo_surface_observer_add_paint_callback(). */
function cairo_surface_observer_add_finish_callback(cairo_surface_t $abstract_surface, callable $func, mixed $data): int {}

/** $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t. */
function cairo_surface_observer_print(cairo_surface_t $abstract_surface, callable $write_func, mixed $closure): int {}

/** $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t. */
function cairo_device_observer_print(cairo_device_t $abstract_device, callable $write_func, mixed $closure): int {}

/** $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t. */
function cairo_surface_write_to_png_stream(cairo_surface_t $surface, callable $write_func, mixed $closure): int {}

/**
 * $read_func(mixed $closure, &$data, int $length): int, a cairo_status_t. cairo reads $length bytes of the
 * string left in $data, zero past it.
 */
function cairo_image_surface_create_from_png_stream(callable $read_func, mixed $closure): ?cairo_surface_t {}

/**
 * cairo keeps a copy of (unsigned long) $length bytes of $data, zero past the string, until it releases the mime
 * data; then $destroy is called with $closure. A null $data removes the mime data.
 */
function cairo_surface_set_mime_data(cairo_surface_t $surface, string $mime_type, ?string $data, int $length, ?callable $destroy, mixed $closure): int {}

/** $data becomes a copy of the mime data, or null; $length its length. */
function cairo_surface_get_mime_data(cairo_surface_t $surface, string $mime_type, mixed &$data, mixed &$length): void {}

/** $data is the address of stride * height bytes the caller keeps alive while the surface uses them. */
function cairo_image_surface_create_for_data(int $data, int $format, int $width, int $height, int $stride): ?cairo_surface_t {}

/**
 * The pixels as C returns them: the address (0 when cairo returns NULL), valid while the surface lives. With
 * $copy, a string copy of stride x height bytes (null when cairo returns NULL). cairo_surface_flush() first, as in C.
 */
function cairo_image_surface_get_data(cairo_surface_t $surface, bool $copy = false): string|int|null {}

/** cairo destroys $image: its handle then holds NULL. */
function cairo_surface_unmap_image(cairo_surface_t $surface, cairo_surface_t $image): void {}

/** The binding holds a reference on the device while it is acquired. */
function cairo_device_acquire(cairo_device_t $device): int {}

/** $device is acquired: a cairo_device_acquire() on it has not been released yet. */
function cairo_device_release(cairo_device_t $device): void {}

/** Neither scale is 0 while the surface is not in error or finished. */
function cairo_surface_set_device_scale(cairo_surface_t $surface, float $x_scale, float $y_scale): void {}

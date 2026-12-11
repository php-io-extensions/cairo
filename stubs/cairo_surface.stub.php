<?php

/** @generate-function-entries */

/* cairo.h: surfaces, image and recording surfaces, observers, devices, PNG and mime data. */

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

function cairo_device_to_user(cairo_t $cr, mixed &$x, mixed &$y): void {}

function cairo_device_to_user_distance(cairo_t $cr, mixed &$dx, mixed &$dy): void {}

function cairo_device_reference(cairo_device_t $device): ?cairo_device_t {}

function cairo_device_get_type(cairo_device_t $device): int {}

function cairo_device_status(cairo_device_t $device): int {}

function cairo_device_flush(cairo_device_t $device): void {}

function cairo_device_finish(cairo_device_t $device): void {}

function cairo_device_get_reference_count(cairo_device_t $device): int {}

function cairo_surface_create_similar(cairo_surface_t $other, int $content, int $width, int $height): ?cairo_surface_t {}

function cairo_surface_create_similar_image(cairo_surface_t $other, int $format, int $width, int $height): ?cairo_surface_t {}

function cairo_surface_map_to_image(cairo_surface_t $surface, ?cairo_rectangle_int_t $extents): ?cairo_surface_t {}

function cairo_surface_create_for_rectangle(cairo_surface_t $target, float $x, float $y, float $width, float $height): ?cairo_surface_t {}

function cairo_surface_create_observer(cairo_surface_t $target, int $mode): ?cairo_surface_t {}

function cairo_surface_observer_elapsed(cairo_surface_t $abstract_surface): float {}

function cairo_device_observer_elapsed(cairo_device_t $abstract_device): float {}

function cairo_device_observer_paint_elapsed(cairo_device_t $abstract_device): float {}

function cairo_device_observer_mask_elapsed(cairo_device_t $abstract_device): float {}

function cairo_device_observer_fill_elapsed(cairo_device_t $abstract_device): float {}

function cairo_device_observer_stroke_elapsed(cairo_device_t $abstract_device): float {}

function cairo_device_observer_glyphs_elapsed(cairo_device_t $abstract_device): float {}

function cairo_surface_reference(cairo_surface_t $surface): ?cairo_surface_t {}

function cairo_surface_finish(cairo_surface_t $surface): void {}

function cairo_surface_get_device(cairo_surface_t $surface): ?cairo_device_t {}

function cairo_surface_get_reference_count(cairo_surface_t $surface): int {}

function cairo_surface_status(cairo_surface_t $surface): int {}

function cairo_surface_get_type(cairo_surface_t $surface): int {}

function cairo_surface_get_content(cairo_surface_t $surface): int {}

function cairo_surface_write_to_png(cairo_surface_t $surface, string $filename): int {}

function cairo_surface_supports_mime_type(cairo_surface_t $surface, string $mime_type): bool {}

function cairo_surface_get_font_options(cairo_surface_t $surface, cairo_font_options_t $options): void {}

function cairo_surface_flush(cairo_surface_t $surface): void {}

function cairo_surface_mark_dirty(cairo_surface_t $surface): void {}

function cairo_surface_mark_dirty_rectangle(cairo_surface_t $surface, int $x, int $y, int $width, int $height): void {}

function cairo_surface_get_device_scale(cairo_surface_t $surface, mixed &$x_scale, mixed &$y_scale): void {}

function cairo_surface_set_device_offset(cairo_surface_t $surface, float $x_offset, float $y_offset): void {}

function cairo_surface_get_device_offset(cairo_surface_t $surface, mixed &$x_offset, mixed &$y_offset): void {}

function cairo_surface_set_fallback_resolution(cairo_surface_t $surface, float $x_pixels_per_inch, float $y_pixels_per_inch): void {}

function cairo_surface_get_fallback_resolution(cairo_surface_t $surface, mixed &$x_pixels_per_inch, mixed &$y_pixels_per_inch): void {}

function cairo_surface_copy_page(cairo_surface_t $surface): void {}

function cairo_surface_show_page(cairo_surface_t $surface): void {}

function cairo_surface_has_show_text_glyphs(cairo_surface_t $surface): bool {}

function cairo_image_surface_create(int $format, int $width, int $height): ?cairo_surface_t {}

function cairo_format_stride_for_width(int $format, int $width): int {}

function cairo_image_surface_get_format(cairo_surface_t $surface): int {}

function cairo_image_surface_get_width(cairo_surface_t $surface): int {}

function cairo_image_surface_get_height(cairo_surface_t $surface): int {}

function cairo_image_surface_get_stride(cairo_surface_t $surface): int {}

function cairo_image_surface_create_from_png(string $filename): ?cairo_surface_t {}

function cairo_recording_surface_create(int $content, ?cairo_rectangle_t $extents): ?cairo_surface_t {}

function cairo_recording_surface_ink_extents(cairo_surface_t $surface, mixed &$x0, mixed &$y0, mixed &$width, mixed &$height): void {}

function cairo_recording_surface_get_extents(cairo_surface_t $surface, cairo_rectangle_t $extents): bool {}

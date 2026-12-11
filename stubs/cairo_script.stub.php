<?php

/** @generate-function-entries */

/* cairo-script.h: script devices and surfaces. */

/**
 * $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t, called on this thread until the
 * device is finished; the device keeps it and $closure.
 */
function cairo_script_create_for_stream(callable $write_func, mixed $closure): ?cairo_device_t {}

/** $len bytes of $comment (negative: up to its first NUL), zero past the string. */
function cairo_script_write_comment(cairo_device_t $script, string $comment, int $len): void {}

function cairo_script_create(?string $filename): ?cairo_device_t {}

function cairo_script_set_mode(cairo_device_t $script, int $mode): void {}

function cairo_script_get_mode(cairo_device_t $script): int {}

function cairo_script_surface_create(cairo_device_t $script, int $content, float $width, float $height): ?cairo_surface_t {}

function cairo_script_surface_create_for_target(cairo_device_t $script, cairo_surface_t $target): ?cairo_surface_t {}

function cairo_script_from_recording_surface(cairo_device_t $script, cairo_surface_t $recording_surface): int {}

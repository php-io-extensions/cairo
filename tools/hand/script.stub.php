/**
 * $write_func(mixed $closure, string $data, int $length): int, a cairo_status_t, called on this thread until the
 * device is finished; the device keeps it and $closure.
 */
function cairo_script_create_for_stream(callable $write_func, mixed $closure): ?cairo_device_t {}

/** $len bytes of $comment (negative: up to its first NUL), zero past the string. */
function cairo_script_write_comment(cairo_device_t $script, string $comment, int $len): void {}

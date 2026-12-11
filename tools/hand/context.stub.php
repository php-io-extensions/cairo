/** Drops the handle's reference; the handle then holds NULL. */
function cairo_destroy(cairo_t $cr): void {}

/**
 * $user_data is kept under $key (the key object's address is the key; the object is held while the data is
 * set). $destroy is called with $user_data when cairo releases it. A null $user_data removes the data.
 */
function cairo_set_user_data(cairo_t $cr, cairo_user_data_key_t $key, mixed $user_data, ?callable $destroy): int {}

/** The value set under $key through cairo_set_user_data(), or null. */
function cairo_get_user_data(cairo_t $cr, cairo_user_data_key_t $key): mixed {}

/** $dashes: a list of floats, $num_dashes elements of it read, zero past the list. */
function cairo_set_dash(cairo_t $cr, array $dashes, int $num_dashes, float $offset): void {}

/** $dashes becomes the cairo_get_dash_count() dashes, as a list. */
function cairo_get_dash(cairo_t $cr, mixed &$dashes, mixed &$offset): void {}

/** The path cairo allocated; dropping the object frees it. */
function cairo_copy_path(cairo_t $cr): cairo_path_t {}

/** The path cairo allocated; dropping the object frees it. */
function cairo_copy_path_flat(cairo_t $cr): cairo_path_t {}

/** cairo reads the native path the object holds, not its properties. */
function cairo_append_path(cairo_t $cr, cairo_path_t $path): void {}

/** Frees the native path; the object then holds NULL. */
function cairo_path_destroy(cairo_path_t $path): void {}

/** The list cairo allocated; dropping the object frees it. */
function cairo_copy_clip_rectangle_list(cairo_t $cr): cairo_rectangle_list_t {}

/** Frees the native list; the object then holds NULL. */
function cairo_rectangle_list_destroy(cairo_rectangle_list_t $rectangle_list): void {}

/** $content is one of the three cairo_content_t values while the context is not in error. */
function cairo_push_group_with_content(cairo_t $cr, int $content): void {}

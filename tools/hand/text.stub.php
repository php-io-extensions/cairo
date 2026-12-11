/** Options the handle owns: dropping it destroys them. */
function cairo_font_options_create(): cairo_font_options_t {}

/** Options the handle owns: dropping it destroys them. */
function cairo_font_options_copy(cairo_font_options_t $original): cairo_font_options_t {}

/** Destroys the options; the handle then holds NULL. */
function cairo_font_options_destroy(cairo_font_options_t $options): void {}

/** Drops the handle's reference; the handle then holds NULL. */
function cairo_font_face_destroy(cairo_font_face_t $font_face): void {}

/** Drops the handle's reference; the handle then holds NULL. */
function cairo_scaled_font_destroy(cairo_scaled_font_t $scaled_font): void {}

/** As cairo_set_user_data(). */
function cairo_font_face_set_user_data(cairo_font_face_t $font_face, cairo_user_data_key_t $key, mixed $user_data, ?callable $destroy): int {}

/** As cairo_get_user_data(). */
function cairo_font_face_get_user_data(cairo_font_face_t $font_face, cairo_user_data_key_t $key): mixed {}

/** As cairo_set_user_data(). */
function cairo_scaled_font_set_user_data(cairo_scaled_font_t $scaled_font, cairo_user_data_key_t $key, mixed $user_data, ?callable $destroy): int {}

/** As cairo_get_user_data(). */
function cairo_scaled_font_get_user_data(cairo_scaled_font_t $scaled_font, cairo_user_data_key_t $key): mixed {}

/** The address of the native array, 0 when cairo could not allocate it. */
function cairo_glyph_allocate(int $num_glyphs): int {}

/** Frees the native array at the address. */
function cairo_glyph_free(int $glyphs): void {}

/** The address of the native array, 0 when cairo could not allocate it. */
function cairo_text_cluster_allocate(int $num_clusters): int {}

/** Frees the native array at the address. */
function cairo_text_cluster_free(int $clusters): void {}

/**
 * $glyphs: a list of cairo_glyph_t ($num_glyphs elements of it read, zero past the list) or the address of a
 * native array.
 */
function cairo_show_glyphs(cairo_t $cr, array|int $glyphs, int $num_glyphs): void {}

/**
 * $glyphs as in cairo_show_glyphs(); $clusters: a list of cairo_text_cluster_t ($num_clusters elements of it
 * read, zero past the list) or the address of a native array.
 */
function cairo_show_text_glyphs(cairo_t $cr, ?string $utf8, int $utf8_len, array|int $glyphs, int $num_glyphs, array|int $clusters, int $num_clusters, int $cluster_flags): void {}

/** $glyphs as in cairo_show_glyphs(). */
function cairo_glyph_path(cairo_t $cr, array|int $glyphs, int $num_glyphs): void {}

/** $glyphs as in cairo_show_glyphs(). */
function cairo_glyph_extents(cairo_t $cr, array|int $glyphs, int $num_glyphs, cairo_text_extents_t $extents): void {}

/** $glyphs as in cairo_show_glyphs(). */
function cairo_scaled_font_glyph_extents(cairo_scaled_font_t $scaled_font, array|int $glyphs, int $num_glyphs, cairo_text_extents_t $extents): void {}

/**
 * cairo allocates the glyph and cluster arrays (C's *glyphs and *clusters NULL, clusters asked for): $glyphs and
 * $clusters become lists of cairo_glyph_t and cairo_text_cluster_t, and the native arrays are freed.
 */
function cairo_scaled_font_text_to_glyphs(cairo_scaled_font_t $scaled_font, float $x, float $y, ?string $utf8, int $utf8_len, mixed &$glyphs, mixed &$num_glyphs, mixed &$clusters, mixed &$num_clusters, mixed &$cluster_flags): int {}

function cairo_user_font_face_create(): ?cairo_font_face_t {}

/**
 * $init_func(cairo_scaled_font_t $scaled_font, cairo_t $cr, cairo_font_extents_t $extents): int. The handles are
 * valid while the callable runs; the extents it leaves in $extents go back to cairo.
 */
function cairo_user_font_face_set_init_func(cairo_font_face_t $font_face, ?callable $init_func): void {}

/**
 * $render_glyph_func(cairo_scaled_font_t $scaled_font, int $glyph, cairo_t $cr, cairo_text_extents_t $extents): int.
 * The handles are valid while the callable runs; the extents it leaves in $extents go back to cairo.
 */
function cairo_user_font_face_set_render_glyph_func(cairo_font_face_t $font_face, ?callable $render_glyph_func): void {}

/** As cairo_user_font_face_set_render_glyph_func(). */
function cairo_user_font_face_set_render_color_glyph_func(cairo_font_face_t $font_face, ?callable $render_glyph_func): void {}

/**
 * $text_to_glyphs_func(cairo_scaled_font_t $scaled_font, string $utf8, int $utf8_len, &$glyphs, &$num_glyphs,
 * &$clusters, &$num_clusters, &$cluster_flags): int. $glyphs comes in as [] and $num_glyphs as the size of the
 * array cairo gave; the callable leaves a list of cairo_glyph_t and its count, which the binding copies into
 * that array or into one cairo_glyph_allocate() makes. When cairo asks for no clusters, $clusters,
 * $num_clusters and $cluster_flags come in null and are not read. A negative $num_glyphs is C's: cairo maps the
 * text through the unicode_to_glyph function.
 */
function cairo_user_font_face_set_text_to_glyphs_func(cairo_font_face_t $font_face, ?callable $text_to_glyphs_func): void {}

/** $unicode_to_glyph_func(cairo_scaled_font_t $scaled_font, int $unicode, &$glyph_index): int. */
function cairo_user_font_face_set_unicode_to_glyph_func(cairo_font_face_t $font_face, ?callable $unicode_to_glyph_func): void {}

/** The callable set through this binding, or null (cairo's function is NULL, or not one the binding set). */
function cairo_user_font_face_get_init_func(cairo_font_face_t $font_face): ?callable {}

/** As cairo_user_font_face_get_init_func(). */
function cairo_user_font_face_get_render_glyph_func(cairo_font_face_t $font_face): ?callable {}

/** As cairo_user_font_face_get_init_func(). */
function cairo_user_font_face_get_render_color_glyph_func(cairo_font_face_t $font_face): ?callable {}

/** As cairo_user_font_face_get_init_func(). */
function cairo_user_font_face_get_text_to_glyphs_func(cairo_font_face_t $font_face): ?callable {}

/** As cairo_user_font_face_get_init_func(). */
function cairo_user_font_face_get_unicode_to_glyph_func(cairo_font_face_t $font_face): ?callable {}

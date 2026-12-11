<?php

/** @generate-function-entries */

/* cairo.h: text, glyphs, font options, font faces, scaled fonts, toy and user fonts. */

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

function cairo_font_options_status(cairo_font_options_t $options): int {}

function cairo_font_options_merge(cairo_font_options_t $options, cairo_font_options_t $other): void {}

function cairo_font_options_equal(cairo_font_options_t $options, cairo_font_options_t $other): bool {}

function cairo_font_options_hash(cairo_font_options_t $options): int {}

function cairo_font_options_set_antialias(cairo_font_options_t $options, int $antialias): void {}

function cairo_font_options_get_antialias(cairo_font_options_t $options): int {}

function cairo_font_options_set_subpixel_order(cairo_font_options_t $options, int $subpixel_order): void {}

function cairo_font_options_get_subpixel_order(cairo_font_options_t $options): int {}

function cairo_font_options_set_hint_style(cairo_font_options_t $options, int $hint_style): void {}

function cairo_font_options_get_hint_style(cairo_font_options_t $options): int {}

function cairo_font_options_set_hint_metrics(cairo_font_options_t $options, int $hint_metrics): void {}

function cairo_font_options_get_hint_metrics(cairo_font_options_t $options): int {}

function cairo_font_options_get_variations(cairo_font_options_t $options): ?string {}

function cairo_font_options_set_variations(cairo_font_options_t $options, ?string $variations): void {}

function cairo_font_options_set_color_mode(cairo_font_options_t $options, int $color_mode): void {}

function cairo_font_options_get_color_mode(cairo_font_options_t $options): int {}

function cairo_font_options_get_color_palette(cairo_font_options_t $options): int {}

function cairo_font_options_set_color_palette(cairo_font_options_t $options, int $palette_index): void {}

function cairo_font_options_set_custom_palette_color(cairo_font_options_t $options, int $index, float $red, float $green, float $blue, float $alpha): void {}

function cairo_font_options_get_custom_palette_color(cairo_font_options_t $options, int $index, mixed &$red, mixed &$green, mixed &$blue, mixed &$alpha): int {}

function cairo_select_font_face(cairo_t $cr, ?string $family, int $slant, int $weight): void {}

function cairo_set_font_size(cairo_t $cr, float $size): void {}

function cairo_set_font_matrix(cairo_t $cr, cairo_matrix_t $matrix): void {}

function cairo_get_font_matrix(cairo_t $cr, cairo_matrix_t $matrix): void {}

function cairo_set_font_options(cairo_t $cr, cairo_font_options_t $options): void {}

function cairo_get_font_options(cairo_t $cr, cairo_font_options_t $options): void {}

function cairo_set_font_face(cairo_t $cr, cairo_font_face_t $font_face): void {}

function cairo_get_font_face(cairo_t $cr): ?cairo_font_face_t {}

function cairo_set_scaled_font(cairo_t $cr, cairo_scaled_font_t $scaled_font): void {}

function cairo_get_scaled_font(cairo_t $cr): ?cairo_scaled_font_t {}

function cairo_show_text(cairo_t $cr, ?string $utf8): void {}

function cairo_text_path(cairo_t $cr, ?string $utf8): void {}

function cairo_text_extents(cairo_t $cr, ?string $utf8, cairo_text_extents_t $extents): void {}

function cairo_font_extents(cairo_t $cr, cairo_font_extents_t $extents): void {}

function cairo_font_face_reference(cairo_font_face_t $font_face): ?cairo_font_face_t {}

function cairo_font_face_get_reference_count(cairo_font_face_t $font_face): int {}

function cairo_font_face_status(cairo_font_face_t $font_face): int {}

function cairo_font_face_get_type(cairo_font_face_t $font_face): int {}

function cairo_scaled_font_create(cairo_font_face_t $font_face, cairo_matrix_t $font_matrix, cairo_matrix_t $ctm, cairo_font_options_t $options): ?cairo_scaled_font_t {}

function cairo_scaled_font_reference(cairo_scaled_font_t $scaled_font): ?cairo_scaled_font_t {}

function cairo_scaled_font_get_reference_count(cairo_scaled_font_t $scaled_font): int {}

function cairo_scaled_font_status(cairo_scaled_font_t $scaled_font): int {}

function cairo_scaled_font_get_type(cairo_scaled_font_t $scaled_font): int {}

function cairo_scaled_font_extents(cairo_scaled_font_t $scaled_font, cairo_font_extents_t $extents): void {}

function cairo_scaled_font_text_extents(cairo_scaled_font_t $scaled_font, ?string $utf8, cairo_text_extents_t $extents): void {}

function cairo_scaled_font_get_font_face(cairo_scaled_font_t $scaled_font): ?cairo_font_face_t {}

function cairo_scaled_font_get_font_matrix(cairo_scaled_font_t $scaled_font, cairo_matrix_t $font_matrix): void {}

function cairo_scaled_font_get_ctm(cairo_scaled_font_t $scaled_font, cairo_matrix_t $ctm): void {}

function cairo_scaled_font_get_scale_matrix(cairo_scaled_font_t $scaled_font, cairo_matrix_t $scale_matrix): void {}

function cairo_scaled_font_get_font_options(cairo_scaled_font_t $scaled_font, cairo_font_options_t $options): void {}

function cairo_toy_font_face_create(?string $family, int $slant, int $weight): ?cairo_font_face_t {}

function cairo_toy_font_face_get_family(cairo_font_face_t $font_face): ?string {}

function cairo_toy_font_face_get_slant(cairo_font_face_t $font_face): int {}

function cairo_toy_font_face_get_weight(cairo_font_face_t $font_face): int {}

function cairo_user_scaled_font_get_foreground_marker(cairo_scaled_font_t $scaled_font): ?cairo_pattern_t {}

function cairo_user_scaled_font_get_foreground_source(cairo_scaled_font_t $scaled_font): ?cairo_pattern_t {}

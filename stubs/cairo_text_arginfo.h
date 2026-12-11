/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 3b03b46377f27e0b1f2f9a5453e9ddaab10d9fa1 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_font_options_create, 0, 0, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_font_options_copy, 0, 1, cairo_font_options_t, 0)
	ZEND_ARG_OBJ_INFO(0, original, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_face_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_face_set_user_data, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, destroy, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_face_get_user_data, 0, 2, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_set_user_data, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, destroy, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_get_user_data, 0, 2, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_glyph_allocate, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, num_glyphs, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_glyph_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, glyphs, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_text_cluster_allocate, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, num_clusters, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_text_cluster_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, clusters, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_show_glyphs, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_MASK(0, glyphs, MAY_BE_ARRAY|MAY_BE_LONG, NULL)
	ZEND_ARG_TYPE_INFO(0, num_glyphs, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_show_text_glyphs, 0, 8, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, utf8, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, utf8_len, IS_LONG, 0)
	ZEND_ARG_TYPE_MASK(0, glyphs, MAY_BE_ARRAY|MAY_BE_LONG, NULL)
	ZEND_ARG_TYPE_INFO(0, num_glyphs, IS_LONG, 0)
	ZEND_ARG_TYPE_MASK(0, clusters, MAY_BE_ARRAY|MAY_BE_LONG, NULL)
	ZEND_ARG_TYPE_INFO(0, num_clusters, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cluster_flags, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_glyph_path arginfo_cairo_show_glyphs

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_glyph_extents, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_MASK(0, glyphs, MAY_BE_ARRAY|MAY_BE_LONG, NULL)
	ZEND_ARG_TYPE_INFO(0, num_glyphs, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_text_extents_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_glyph_extents, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_TYPE_MASK(0, glyphs, MAY_BE_ARRAY|MAY_BE_LONG, NULL)
	ZEND_ARG_TYPE_INFO(0, num_glyphs, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_text_extents_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_text_to_glyphs, 0, 10, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, utf8, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, utf8_len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, glyphs, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, num_glyphs, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, clusters, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, num_clusters, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, cluster_flags, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_user_font_face_create, 0, 0, cairo_font_face_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_user_font_face_set_init_func, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
	ZEND_ARG_TYPE_INFO(0, init_func, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_user_font_face_set_render_glyph_func, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
	ZEND_ARG_TYPE_INFO(0, render_glyph_func, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

#define arginfo_cairo_user_font_face_set_render_color_glyph_func arginfo_cairo_user_font_face_set_render_glyph_func

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_user_font_face_set_text_to_glyphs_func, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
	ZEND_ARG_TYPE_INFO(0, text_to_glyphs_func, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_user_font_face_set_unicode_to_glyph_func, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
	ZEND_ARG_TYPE_INFO(0, unicode_to_glyph_func, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_user_font_face_get_init_func, 0, 1, IS_CALLABLE, 1)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_user_font_face_get_render_glyph_func arginfo_cairo_user_font_face_get_init_func

#define arginfo_cairo_user_font_face_get_render_color_glyph_func arginfo_cairo_user_font_face_get_init_func

#define arginfo_cairo_user_font_face_get_text_to_glyphs_func arginfo_cairo_user_font_face_get_init_func

#define arginfo_cairo_user_font_face_get_unicode_to_glyph_func arginfo_cairo_user_font_face_get_init_func

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_status, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_merge, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_OBJ_INFO(0, other, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_equal, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_OBJ_INFO(0, other, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_font_options_hash arginfo_cairo_font_options_status

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_set_antialias, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, antialias, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_font_options_get_antialias arginfo_cairo_font_options_status

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_set_subpixel_order, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, subpixel_order, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_font_options_get_subpixel_order arginfo_cairo_font_options_status

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_set_hint_style, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, hint_style, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_font_options_get_hint_style arginfo_cairo_font_options_status

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_set_hint_metrics, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, hint_metrics, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_font_options_get_hint_metrics arginfo_cairo_font_options_status

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_get_variations, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_set_variations, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, variations, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_set_color_mode, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, color_mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_font_options_get_color_mode arginfo_cairo_font_options_status

#define arginfo_cairo_font_options_get_color_palette arginfo_cairo_font_options_status

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_set_color_palette, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, palette_index, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_set_custom_palette_color, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, alpha, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_options_get_custom_palette_color, 0, 6, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, red, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, green, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, blue, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, alpha, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_select_font_face, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, family, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, slant, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, weight, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_font_size, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_font_matrix, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_get_font_matrix arginfo_cairo_set_font_matrix

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_font_options, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_get_font_options arginfo_cairo_set_font_options

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_font_face, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_get_font_face, 0, 1, cairo_font_face_t, 1)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_scaled_font, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_get_scaled_font, 0, 1, cairo_scaled_font_t, 1)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_show_text, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, utf8, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_cairo_text_path arginfo_cairo_show_text

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_text_extents, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, utf8, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_text_extents_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_extents, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_font_extents_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_font_face_reference, 0, 1, cairo_font_face_t, 1)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_font_face_get_reference_count, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_font_face_status arginfo_cairo_font_face_get_reference_count

#define arginfo_cairo_font_face_get_type arginfo_cairo_font_face_get_reference_count

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_scaled_font_create, 0, 4, cairo_scaled_font_t, 1)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
	ZEND_ARG_OBJ_INFO(0, font_matrix, cairo_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, ctm, cairo_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_scaled_font_reference, 0, 1, cairo_scaled_font_t, 1)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_get_reference_count, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_scaled_font_status arginfo_cairo_scaled_font_get_reference_count

#define arginfo_cairo_scaled_font_get_type arginfo_cairo_scaled_font_get_reference_count

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_extents, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_font_extents_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_text_extents, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_TYPE_INFO(0, utf8, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_text_extents_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_scaled_font_get_font_face, 0, 1, cairo_font_face_t, 1)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_get_font_matrix, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_OBJ_INFO(0, font_matrix, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_get_ctm, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_OBJ_INFO(0, ctm, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_get_scale_matrix, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_OBJ_INFO(0, scale_matrix, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scaled_font_get_font_options, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_toy_font_face_create, 0, 3, cairo_font_face_t, 1)
	ZEND_ARG_TYPE_INFO(0, family, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, slant, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, weight, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_toy_font_face_get_family, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_toy_font_face_get_slant arginfo_cairo_font_face_get_reference_count

#define arginfo_cairo_toy_font_face_get_weight arginfo_cairo_font_face_get_reference_count

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_user_scaled_font_get_foreground_marker, 0, 1, cairo_pattern_t, 1)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_user_scaled_font_get_foreground_source arginfo_cairo_user_scaled_font_get_foreground_marker

ZEND_FUNCTION(cairo_font_options_create);
ZEND_FUNCTION(cairo_font_options_copy);
ZEND_FUNCTION(cairo_font_options_destroy);
ZEND_FUNCTION(cairo_font_face_destroy);
ZEND_FUNCTION(cairo_scaled_font_destroy);
ZEND_FUNCTION(cairo_font_face_set_user_data);
ZEND_FUNCTION(cairo_font_face_get_user_data);
ZEND_FUNCTION(cairo_scaled_font_set_user_data);
ZEND_FUNCTION(cairo_scaled_font_get_user_data);
ZEND_FUNCTION(cairo_glyph_allocate);
ZEND_FUNCTION(cairo_glyph_free);
ZEND_FUNCTION(cairo_text_cluster_allocate);
ZEND_FUNCTION(cairo_text_cluster_free);
ZEND_FUNCTION(cairo_show_glyphs);
ZEND_FUNCTION(cairo_show_text_glyphs);
ZEND_FUNCTION(cairo_glyph_path);
ZEND_FUNCTION(cairo_glyph_extents);
ZEND_FUNCTION(cairo_scaled_font_glyph_extents);
ZEND_FUNCTION(cairo_scaled_font_text_to_glyphs);
ZEND_FUNCTION(cairo_user_font_face_create);
ZEND_FUNCTION(cairo_user_font_face_set_init_func);
ZEND_FUNCTION(cairo_user_font_face_set_render_glyph_func);
ZEND_FUNCTION(cairo_user_font_face_set_render_color_glyph_func);
ZEND_FUNCTION(cairo_user_font_face_set_text_to_glyphs_func);
ZEND_FUNCTION(cairo_user_font_face_set_unicode_to_glyph_func);
ZEND_FUNCTION(cairo_user_font_face_get_init_func);
ZEND_FUNCTION(cairo_user_font_face_get_render_glyph_func);
ZEND_FUNCTION(cairo_user_font_face_get_render_color_glyph_func);
ZEND_FUNCTION(cairo_user_font_face_get_text_to_glyphs_func);
ZEND_FUNCTION(cairo_user_font_face_get_unicode_to_glyph_func);
ZEND_FUNCTION(cairo_font_options_status);
ZEND_FUNCTION(cairo_font_options_merge);
ZEND_FUNCTION(cairo_font_options_equal);
ZEND_FUNCTION(cairo_font_options_hash);
ZEND_FUNCTION(cairo_font_options_set_antialias);
ZEND_FUNCTION(cairo_font_options_get_antialias);
ZEND_FUNCTION(cairo_font_options_set_subpixel_order);
ZEND_FUNCTION(cairo_font_options_get_subpixel_order);
ZEND_FUNCTION(cairo_font_options_set_hint_style);
ZEND_FUNCTION(cairo_font_options_get_hint_style);
ZEND_FUNCTION(cairo_font_options_set_hint_metrics);
ZEND_FUNCTION(cairo_font_options_get_hint_metrics);
ZEND_FUNCTION(cairo_font_options_get_variations);
ZEND_FUNCTION(cairo_font_options_set_variations);
ZEND_FUNCTION(cairo_font_options_set_color_mode);
ZEND_FUNCTION(cairo_font_options_get_color_mode);
ZEND_FUNCTION(cairo_font_options_get_color_palette);
ZEND_FUNCTION(cairo_font_options_set_color_palette);
ZEND_FUNCTION(cairo_font_options_set_custom_palette_color);
ZEND_FUNCTION(cairo_font_options_get_custom_palette_color);
ZEND_FUNCTION(cairo_select_font_face);
ZEND_FUNCTION(cairo_set_font_size);
ZEND_FUNCTION(cairo_set_font_matrix);
ZEND_FUNCTION(cairo_get_font_matrix);
ZEND_FUNCTION(cairo_set_font_options);
ZEND_FUNCTION(cairo_get_font_options);
ZEND_FUNCTION(cairo_set_font_face);
ZEND_FUNCTION(cairo_get_font_face);
ZEND_FUNCTION(cairo_set_scaled_font);
ZEND_FUNCTION(cairo_get_scaled_font);
ZEND_FUNCTION(cairo_show_text);
ZEND_FUNCTION(cairo_text_path);
ZEND_FUNCTION(cairo_text_extents);
ZEND_FUNCTION(cairo_font_extents);
ZEND_FUNCTION(cairo_font_face_reference);
ZEND_FUNCTION(cairo_font_face_get_reference_count);
ZEND_FUNCTION(cairo_font_face_status);
ZEND_FUNCTION(cairo_font_face_get_type);
ZEND_FUNCTION(cairo_scaled_font_create);
ZEND_FUNCTION(cairo_scaled_font_reference);
ZEND_FUNCTION(cairo_scaled_font_get_reference_count);
ZEND_FUNCTION(cairo_scaled_font_status);
ZEND_FUNCTION(cairo_scaled_font_get_type);
ZEND_FUNCTION(cairo_scaled_font_extents);
ZEND_FUNCTION(cairo_scaled_font_text_extents);
ZEND_FUNCTION(cairo_scaled_font_get_font_face);
ZEND_FUNCTION(cairo_scaled_font_get_font_matrix);
ZEND_FUNCTION(cairo_scaled_font_get_ctm);
ZEND_FUNCTION(cairo_scaled_font_get_scale_matrix);
ZEND_FUNCTION(cairo_scaled_font_get_font_options);
ZEND_FUNCTION(cairo_toy_font_face_create);
ZEND_FUNCTION(cairo_toy_font_face_get_family);
ZEND_FUNCTION(cairo_toy_font_face_get_slant);
ZEND_FUNCTION(cairo_toy_font_face_get_weight);
ZEND_FUNCTION(cairo_user_scaled_font_get_foreground_marker);
ZEND_FUNCTION(cairo_user_scaled_font_get_foreground_source);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_font_options_create, arginfo_cairo_font_options_create)
	ZEND_FE(cairo_font_options_copy, arginfo_cairo_font_options_copy)
	ZEND_FE(cairo_font_options_destroy, arginfo_cairo_font_options_destroy)
	ZEND_FE(cairo_font_face_destroy, arginfo_cairo_font_face_destroy)
	ZEND_FE(cairo_scaled_font_destroy, arginfo_cairo_scaled_font_destroy)
	ZEND_FE(cairo_font_face_set_user_data, arginfo_cairo_font_face_set_user_data)
	ZEND_FE(cairo_font_face_get_user_data, arginfo_cairo_font_face_get_user_data)
	ZEND_FE(cairo_scaled_font_set_user_data, arginfo_cairo_scaled_font_set_user_data)
	ZEND_FE(cairo_scaled_font_get_user_data, arginfo_cairo_scaled_font_get_user_data)
	ZEND_FE(cairo_glyph_allocate, arginfo_cairo_glyph_allocate)
	ZEND_FE(cairo_glyph_free, arginfo_cairo_glyph_free)
	ZEND_FE(cairo_text_cluster_allocate, arginfo_cairo_text_cluster_allocate)
	ZEND_FE(cairo_text_cluster_free, arginfo_cairo_text_cluster_free)
	ZEND_FE(cairo_show_glyphs, arginfo_cairo_show_glyphs)
	ZEND_FE(cairo_show_text_glyphs, arginfo_cairo_show_text_glyphs)
	ZEND_FE(cairo_glyph_path, arginfo_cairo_glyph_path)
	ZEND_FE(cairo_glyph_extents, arginfo_cairo_glyph_extents)
	ZEND_FE(cairo_scaled_font_glyph_extents, arginfo_cairo_scaled_font_glyph_extents)
	ZEND_FE(cairo_scaled_font_text_to_glyphs, arginfo_cairo_scaled_font_text_to_glyphs)
	ZEND_FE(cairo_user_font_face_create, arginfo_cairo_user_font_face_create)
	ZEND_FE(cairo_user_font_face_set_init_func, arginfo_cairo_user_font_face_set_init_func)
	ZEND_FE(cairo_user_font_face_set_render_glyph_func, arginfo_cairo_user_font_face_set_render_glyph_func)
	ZEND_FE(cairo_user_font_face_set_render_color_glyph_func, arginfo_cairo_user_font_face_set_render_color_glyph_func)
	ZEND_FE(cairo_user_font_face_set_text_to_glyphs_func, arginfo_cairo_user_font_face_set_text_to_glyphs_func)
	ZEND_FE(cairo_user_font_face_set_unicode_to_glyph_func, arginfo_cairo_user_font_face_set_unicode_to_glyph_func)
	ZEND_FE(cairo_user_font_face_get_init_func, arginfo_cairo_user_font_face_get_init_func)
	ZEND_FE(cairo_user_font_face_get_render_glyph_func, arginfo_cairo_user_font_face_get_render_glyph_func)
	ZEND_FE(cairo_user_font_face_get_render_color_glyph_func, arginfo_cairo_user_font_face_get_render_color_glyph_func)
	ZEND_FE(cairo_user_font_face_get_text_to_glyphs_func, arginfo_cairo_user_font_face_get_text_to_glyphs_func)
	ZEND_FE(cairo_user_font_face_get_unicode_to_glyph_func, arginfo_cairo_user_font_face_get_unicode_to_glyph_func)
	ZEND_FE(cairo_font_options_status, arginfo_cairo_font_options_status)
	ZEND_FE(cairo_font_options_merge, arginfo_cairo_font_options_merge)
	ZEND_FE(cairo_font_options_equal, arginfo_cairo_font_options_equal)
	ZEND_FE(cairo_font_options_hash, arginfo_cairo_font_options_hash)
	ZEND_FE(cairo_font_options_set_antialias, arginfo_cairo_font_options_set_antialias)
	ZEND_FE(cairo_font_options_get_antialias, arginfo_cairo_font_options_get_antialias)
	ZEND_FE(cairo_font_options_set_subpixel_order, arginfo_cairo_font_options_set_subpixel_order)
	ZEND_FE(cairo_font_options_get_subpixel_order, arginfo_cairo_font_options_get_subpixel_order)
	ZEND_FE(cairo_font_options_set_hint_style, arginfo_cairo_font_options_set_hint_style)
	ZEND_FE(cairo_font_options_get_hint_style, arginfo_cairo_font_options_get_hint_style)
	ZEND_FE(cairo_font_options_set_hint_metrics, arginfo_cairo_font_options_set_hint_metrics)
	ZEND_FE(cairo_font_options_get_hint_metrics, arginfo_cairo_font_options_get_hint_metrics)
	ZEND_FE(cairo_font_options_get_variations, arginfo_cairo_font_options_get_variations)
	ZEND_FE(cairo_font_options_set_variations, arginfo_cairo_font_options_set_variations)
	ZEND_FE(cairo_font_options_set_color_mode, arginfo_cairo_font_options_set_color_mode)
	ZEND_FE(cairo_font_options_get_color_mode, arginfo_cairo_font_options_get_color_mode)
	ZEND_FE(cairo_font_options_get_color_palette, arginfo_cairo_font_options_get_color_palette)
	ZEND_FE(cairo_font_options_set_color_palette, arginfo_cairo_font_options_set_color_palette)
	ZEND_FE(cairo_font_options_set_custom_palette_color, arginfo_cairo_font_options_set_custom_palette_color)
	ZEND_FE(cairo_font_options_get_custom_palette_color, arginfo_cairo_font_options_get_custom_palette_color)
	ZEND_FE(cairo_select_font_face, arginfo_cairo_select_font_face)
	ZEND_FE(cairo_set_font_size, arginfo_cairo_set_font_size)
	ZEND_FE(cairo_set_font_matrix, arginfo_cairo_set_font_matrix)
	ZEND_FE(cairo_get_font_matrix, arginfo_cairo_get_font_matrix)
	ZEND_FE(cairo_set_font_options, arginfo_cairo_set_font_options)
	ZEND_FE(cairo_get_font_options, arginfo_cairo_get_font_options)
	ZEND_FE(cairo_set_font_face, arginfo_cairo_set_font_face)
	ZEND_FE(cairo_get_font_face, arginfo_cairo_get_font_face)
	ZEND_FE(cairo_set_scaled_font, arginfo_cairo_set_scaled_font)
	ZEND_FE(cairo_get_scaled_font, arginfo_cairo_get_scaled_font)
	ZEND_FE(cairo_show_text, arginfo_cairo_show_text)
	ZEND_FE(cairo_text_path, arginfo_cairo_text_path)
	ZEND_FE(cairo_text_extents, arginfo_cairo_text_extents)
	ZEND_FE(cairo_font_extents, arginfo_cairo_font_extents)
	ZEND_FE(cairo_font_face_reference, arginfo_cairo_font_face_reference)
	ZEND_FE(cairo_font_face_get_reference_count, arginfo_cairo_font_face_get_reference_count)
	ZEND_FE(cairo_font_face_status, arginfo_cairo_font_face_status)
	ZEND_FE(cairo_font_face_get_type, arginfo_cairo_font_face_get_type)
	ZEND_FE(cairo_scaled_font_create, arginfo_cairo_scaled_font_create)
	ZEND_FE(cairo_scaled_font_reference, arginfo_cairo_scaled_font_reference)
	ZEND_FE(cairo_scaled_font_get_reference_count, arginfo_cairo_scaled_font_get_reference_count)
	ZEND_FE(cairo_scaled_font_status, arginfo_cairo_scaled_font_status)
	ZEND_FE(cairo_scaled_font_get_type, arginfo_cairo_scaled_font_get_type)
	ZEND_FE(cairo_scaled_font_extents, arginfo_cairo_scaled_font_extents)
	ZEND_FE(cairo_scaled_font_text_extents, arginfo_cairo_scaled_font_text_extents)
	ZEND_FE(cairo_scaled_font_get_font_face, arginfo_cairo_scaled_font_get_font_face)
	ZEND_FE(cairo_scaled_font_get_font_matrix, arginfo_cairo_scaled_font_get_font_matrix)
	ZEND_FE(cairo_scaled_font_get_ctm, arginfo_cairo_scaled_font_get_ctm)
	ZEND_FE(cairo_scaled_font_get_scale_matrix, arginfo_cairo_scaled_font_get_scale_matrix)
	ZEND_FE(cairo_scaled_font_get_font_options, arginfo_cairo_scaled_font_get_font_options)
	ZEND_FE(cairo_toy_font_face_create, arginfo_cairo_toy_font_face_create)
	ZEND_FE(cairo_toy_font_face_get_family, arginfo_cairo_toy_font_face_get_family)
	ZEND_FE(cairo_toy_font_face_get_slant, arginfo_cairo_toy_font_face_get_slant)
	ZEND_FE(cairo_toy_font_face_get_weight, arginfo_cairo_toy_font_face_get_weight)
	ZEND_FE(cairo_user_scaled_font_get_foreground_marker, arginfo_cairo_user_scaled_font_get_foreground_marker)
	ZEND_FE(cairo_user_scaled_font_get_foreground_source, arginfo_cairo_user_scaled_font_get_foreground_source)
	ZEND_FE_END
};

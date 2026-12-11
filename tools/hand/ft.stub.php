/** $font_face is not a nil font face (one whose reference count is 0). */
function cairo_ft_font_face_set_synthesize(cairo_font_face_t $font_face, int $synth_flags): void {}

/** As cairo_ft_font_face_set_synthesize(). */
function cairo_ft_font_face_unset_synthesize(cairo_font_face_t $font_face, int $synth_flags): void {}

/** As cairo_ft_font_face_set_synthesize(). */
function cairo_ft_font_face_get_synthesize(cairo_font_face_t $font_face): int {}

/**
 * The FT_Face's address, 0 when cairo returns NULL. The binding holds a reference on the scaled font while any lock
 * on its FT_Face is held.
 */
function cairo_ft_scaled_font_lock_face(cairo_scaled_font_t $scaled_font): int {}

/** A cairo_ft_scaled_font_lock_face() on a scaled font with the same FT_Face is still held. */
function cairo_ft_scaled_font_unlock_face(cairo_scaled_font_t $scaled_font): void {}

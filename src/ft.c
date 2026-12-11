/* cairo-ft.h: FreeType and fontconfig fonts. FT_Face and FcPattern * cross as addresses (an ext-freetype face's or ext-fontconfig pattern's pointer()). */

#include "runtime.h"
#include "cairo-ft.h"
#include "../stubs/cairo_ft_arginfo.h"

/* A font face whose reference count reads 0 is one of cairo's static nil faces (a failed creation): it has no
 * backend, and the cairo_ft_font_face_*_synthesize() functions read its type through it (cairo-ft-font.c:4532). */
static bool phpcairo_nil_face_refused(cairo_font_face_t *font_face)
{
	if (!PHPCAIRO_PROBE_OFF("cairo-font-face-nil") && cairo_font_face_get_reference_count(font_face) == 0) {
		zend_argument_value_error(1, "is a nil font face, which cairo returned for a failed call and has no type to read"); /* binding:cairo-font-face-nil */
		return true;
	}
	return false;
}

ZEND_FUNCTION(cairo_ft_font_face_set_synthesize)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;
	zend_long synth_flags;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_LONG(synth_flags)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if ((font_face == NULL && EG(exception) != NULL) || phpcairo_nil_face_refused(font_face)) {
		RETURN_THROWS();
	}
	cairo_ft_font_face_set_synthesize(font_face, (unsigned int) synth_flags);
}

ZEND_FUNCTION(cairo_ft_font_face_unset_synthesize)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;
	zend_long synth_flags;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_LONG(synth_flags)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if ((font_face == NULL && EG(exception) != NULL) || phpcairo_nil_face_refused(font_face)) {
		RETURN_THROWS();
	}
	cairo_ft_font_face_unset_synthesize(font_face, (unsigned int) synth_flags);
}

ZEND_FUNCTION(cairo_ft_font_face_get_synthesize)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if ((font_face == NULL && EG(exception) != NULL) || phpcairo_nil_face_refused(font_face)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) cairo_ft_font_face_get_synthesize(font_face));
}

ZEND_FUNCTION(cairo_ft_scaled_font_lock_face)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	FT_Face face = cairo_ft_scaled_font_lock_face(scaled_font);
	if (face != NULL) {
		phpcairo_held_add(PHPCAIRO_HELD_FT_FACE, face, scaled_font);
	}
	RETURN_LONG((zend_long) (uintptr_t) face);
}

ZEND_FUNCTION(cairo_ft_scaled_font_unlock_face)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;
	phpcairo_held_kind kind;
	void *drop;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* cairo asserts that the unscaled font is locked (cairo-ft-font.c:774); it returns first for a font of another
	 * type or in error. A lock and unlock in a row gives the FT_Face the count is kept under, and leaves cairo's
	 * count as it was. */
	if (!PHPCAIRO_PROBE_OFF("cairo-ft-unlock") && cairo_scaled_font_status(scaled_font) == CAIRO_STATUS_SUCCESS
		&& cairo_scaled_font_get_type(scaled_font) == CAIRO_FONT_TYPE_FT) {
		FT_Face face = cairo_ft_scaled_font_lock_face(scaled_font);

		if (face != NULL) {
			cairo_ft_scaled_font_unlock_face(scaled_font);
			if (phpcairo_held_count(face) == 0) {
				zend_argument_value_error(1, "is not locked: every cairo_ft_scaled_font_lock_face() on its FT_Face has been unlocked"); /* binding:cairo-ft-unlock */
				RETURN_THROWS();
			}
			cairo_ft_scaled_font_unlock_face(scaled_font);
			drop = phpcairo_held_take(face, &kind);
			if (drop != NULL) {
				phpcairo_held_drop(kind, drop);
			}
			return;
		}
	}
	cairo_ft_scaled_font_unlock_face(scaled_font);
}

ZEND_FUNCTION(cairo_ft_font_face_create_for_ft_face)
{
	zend_long face;
	zend_long load_flags;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(face)
		Z_PARAM_LONG(load_flags)
	ZEND_PARSE_PARAMETERS_END();

	cairo_font_face_t *result = cairo_ft_font_face_create_for_ft_face((FT_Face) (uintptr_t) face, (int) load_flags);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_font_face_t);
}

ZEND_FUNCTION(cairo_ft_font_face_create_for_pattern)
{
	zend_long pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(pattern)
	ZEND_PARSE_PARAMETERS_END();

	cairo_font_face_t *result = cairo_ft_font_face_create_for_pattern((FcPattern *) (uintptr_t) pattern);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_font_face_t);
}

ZEND_FUNCTION(cairo_ft_font_options_substitute)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long pattern;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(pattern)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	cairo_ft_font_options_substitute(options, (FcPattern *) (uintptr_t) pattern);
}

void phpcairo_register_ft(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

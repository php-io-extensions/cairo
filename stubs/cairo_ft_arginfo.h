/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: a5873e0cc4684277f7c669a9b5a5da619d768a65 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ft_font_face_set_synthesize, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
	ZEND_ARG_TYPE_INFO(0, synth_flags, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_ft_font_face_unset_synthesize arginfo_cairo_ft_font_face_set_synthesize

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ft_font_face_get_synthesize, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, font_face, cairo_font_face_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ft_scaled_font_lock_face, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ft_scaled_font_unlock_face, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scaled_font, cairo_scaled_font_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_ft_font_face_create_for_ft_face, 0, 2, cairo_font_face_t, 1)
	ZEND_ARG_TYPE_INFO(0, face, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, load_flags, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_ft_font_face_create_for_pattern, 0, 1, cairo_font_face_t, 1)
	ZEND_ARG_TYPE_INFO(0, pattern, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_ft_font_options_substitute, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
	ZEND_ARG_TYPE_INFO(0, pattern, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_ft_font_face_set_synthesize);
ZEND_FUNCTION(cairo_ft_font_face_unset_synthesize);
ZEND_FUNCTION(cairo_ft_font_face_get_synthesize);
ZEND_FUNCTION(cairo_ft_scaled_font_lock_face);
ZEND_FUNCTION(cairo_ft_scaled_font_unlock_face);
ZEND_FUNCTION(cairo_ft_font_face_create_for_ft_face);
ZEND_FUNCTION(cairo_ft_font_face_create_for_pattern);
ZEND_FUNCTION(cairo_ft_font_options_substitute);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_ft_font_face_set_synthesize, arginfo_cairo_ft_font_face_set_synthesize)
	ZEND_FE(cairo_ft_font_face_unset_synthesize, arginfo_cairo_ft_font_face_unset_synthesize)
	ZEND_FE(cairo_ft_font_face_get_synthesize, arginfo_cairo_ft_font_face_get_synthesize)
	ZEND_FE(cairo_ft_scaled_font_lock_face, arginfo_cairo_ft_scaled_font_lock_face)
	ZEND_FE(cairo_ft_scaled_font_unlock_face, arginfo_cairo_ft_scaled_font_unlock_face)
	ZEND_FE(cairo_ft_font_face_create_for_ft_face, arginfo_cairo_ft_font_face_create_for_ft_face)
	ZEND_FE(cairo_ft_font_face_create_for_pattern, arginfo_cairo_ft_font_face_create_for_pattern)
	ZEND_FE(cairo_ft_font_options_substitute, arginfo_cairo_ft_font_options_substitute)
	ZEND_FE_END
};

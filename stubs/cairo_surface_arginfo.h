/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 708274a10e4918e75f7e883a4ee2d7d1a8bd69a9 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_device_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, device, cairo_device_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_set_user_data, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, destroy, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_get_user_data, 0, 2, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_device_set_user_data, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, cairo_device_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, destroy, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_device_get_user_data, 0, 2, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, device, cairo_device_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_observer_add_paint_callback, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, abstract_surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, func, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_surface_observer_add_mask_callback arginfo_cairo_surface_observer_add_paint_callback

#define arginfo_cairo_surface_observer_add_fill_callback arginfo_cairo_surface_observer_add_paint_callback

#define arginfo_cairo_surface_observer_add_stroke_callback arginfo_cairo_surface_observer_add_paint_callback

#define arginfo_cairo_surface_observer_add_glyphs_callback arginfo_cairo_surface_observer_add_paint_callback

#define arginfo_cairo_surface_observer_add_flush_callback arginfo_cairo_surface_observer_add_paint_callback

#define arginfo_cairo_surface_observer_add_finish_callback arginfo_cairo_surface_observer_add_paint_callback

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_observer_print, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, abstract_surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, write_func, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_device_observer_print, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, abstract_device, cairo_device_t, 0)
	ZEND_ARG_TYPE_INFO(0, write_func, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_write_to_png_stream, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, write_func, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_image_surface_create_from_png_stream, 0, 2, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, read_func, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_set_mime_data, 0, 6, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, mime_type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, length, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, destroy, IS_CALLABLE, 1)
	ZEND_ARG_TYPE_INFO(0, closure, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_get_mime_data, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, mime_type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(1, data, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, length, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_image_surface_create_for_data, 0, 5, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, format, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stride, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_cairo_image_surface_get_data, 0, 1, MAY_BE_STRING|MAY_BE_LONG|MAY_BE_NULL)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, copy, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_unmap_image, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_OBJ_INFO(0, image, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_device_acquire, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, cairo_device_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_device_release arginfo_cairo_device_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_set_device_scale, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, x_scale, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y_scale, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_device_to_user, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(1, x, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_device_to_user_distance, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(1, dx, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, dy, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_device_reference, 0, 1, cairo_device_t, 1)
	ZEND_ARG_OBJ_INFO(0, device, cairo_device_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_device_get_type arginfo_cairo_device_acquire

#define arginfo_cairo_device_status arginfo_cairo_device_acquire

#define arginfo_cairo_device_flush arginfo_cairo_device_destroy

#define arginfo_cairo_device_finish arginfo_cairo_device_destroy

#define arginfo_cairo_device_get_reference_count arginfo_cairo_device_acquire

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_surface_create_similar, 0, 4, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, other, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, content, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_surface_create_similar_image, 0, 4, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, other, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, format, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_surface_map_to_image, 0, 2, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_rectangle_int_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_surface_create_for_rectangle, 0, 5, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, target, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_surface_create_observer, 0, 2, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, target, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_observer_elapsed, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, abstract_surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_device_observer_elapsed, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, abstract_device, cairo_device_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_device_observer_paint_elapsed arginfo_cairo_device_observer_elapsed

#define arginfo_cairo_device_observer_mask_elapsed arginfo_cairo_device_observer_elapsed

#define arginfo_cairo_device_observer_fill_elapsed arginfo_cairo_device_observer_elapsed

#define arginfo_cairo_device_observer_stroke_elapsed arginfo_cairo_device_observer_elapsed

#define arginfo_cairo_device_observer_glyphs_elapsed arginfo_cairo_device_observer_elapsed

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_surface_reference, 0, 1, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_surface_finish arginfo_cairo_surface_destroy

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_surface_get_device, 0, 1, cairo_device_t, 1)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_get_reference_count, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_surface_status arginfo_cairo_surface_get_reference_count

#define arginfo_cairo_surface_get_type arginfo_cairo_surface_get_reference_count

#define arginfo_cairo_surface_get_content arginfo_cairo_surface_get_reference_count

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_write_to_png, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, filename, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_supports_mime_type, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, mime_type, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_get_font_options, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_OBJ_INFO(0, options, cairo_font_options_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_surface_flush arginfo_cairo_surface_destroy

#define arginfo_cairo_surface_mark_dirty arginfo_cairo_surface_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_mark_dirty_rectangle, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_get_device_scale, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(1, x_scale, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y_scale, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_set_device_offset, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, x_offset, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y_offset, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_get_device_offset, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(1, x_offset, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y_offset, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_set_fallback_resolution, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, x_pixels_per_inch, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y_pixels_per_inch, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_get_fallback_resolution, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(1, x_pixels_per_inch, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y_pixels_per_inch, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_surface_copy_page arginfo_cairo_surface_destroy

#define arginfo_cairo_surface_show_page arginfo_cairo_surface_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_surface_has_show_text_glyphs, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_image_surface_create, 0, 3, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, format, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_format_stride_for_width, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, format, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_image_surface_get_format arginfo_cairo_surface_get_reference_count

#define arginfo_cairo_image_surface_get_width arginfo_cairo_surface_get_reference_count

#define arginfo_cairo_image_surface_get_height arginfo_cairo_surface_get_reference_count

#define arginfo_cairo_image_surface_get_stride arginfo_cairo_surface_get_reference_count

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_image_surface_create_from_png, 0, 1, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, filename, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_recording_surface_create, 0, 2, cairo_surface_t, 1)
	ZEND_ARG_TYPE_INFO(0, content, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_rectangle_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_recording_surface_ink_extents, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(1, x0, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y0, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, width, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, height, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_recording_surface_get_extents, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_OBJ_INFO(0, extents, cairo_rectangle_t, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_surface_destroy);
ZEND_FUNCTION(cairo_device_destroy);
ZEND_FUNCTION(cairo_surface_set_user_data);
ZEND_FUNCTION(cairo_surface_get_user_data);
ZEND_FUNCTION(cairo_device_set_user_data);
ZEND_FUNCTION(cairo_device_get_user_data);
ZEND_FUNCTION(cairo_surface_observer_add_paint_callback);
ZEND_FUNCTION(cairo_surface_observer_add_mask_callback);
ZEND_FUNCTION(cairo_surface_observer_add_fill_callback);
ZEND_FUNCTION(cairo_surface_observer_add_stroke_callback);
ZEND_FUNCTION(cairo_surface_observer_add_glyphs_callback);
ZEND_FUNCTION(cairo_surface_observer_add_flush_callback);
ZEND_FUNCTION(cairo_surface_observer_add_finish_callback);
ZEND_FUNCTION(cairo_surface_observer_print);
ZEND_FUNCTION(cairo_device_observer_print);
ZEND_FUNCTION(cairo_surface_write_to_png_stream);
ZEND_FUNCTION(cairo_image_surface_create_from_png_stream);
ZEND_FUNCTION(cairo_surface_set_mime_data);
ZEND_FUNCTION(cairo_surface_get_mime_data);
ZEND_FUNCTION(cairo_image_surface_create_for_data);
ZEND_FUNCTION(cairo_image_surface_get_data);
ZEND_FUNCTION(cairo_surface_unmap_image);
ZEND_FUNCTION(cairo_device_acquire);
ZEND_FUNCTION(cairo_device_release);
ZEND_FUNCTION(cairo_surface_set_device_scale);
ZEND_FUNCTION(cairo_device_to_user);
ZEND_FUNCTION(cairo_device_to_user_distance);
ZEND_FUNCTION(cairo_device_reference);
ZEND_FUNCTION(cairo_device_get_type);
ZEND_FUNCTION(cairo_device_status);
ZEND_FUNCTION(cairo_device_flush);
ZEND_FUNCTION(cairo_device_finish);
ZEND_FUNCTION(cairo_device_get_reference_count);
ZEND_FUNCTION(cairo_surface_create_similar);
ZEND_FUNCTION(cairo_surface_create_similar_image);
ZEND_FUNCTION(cairo_surface_map_to_image);
ZEND_FUNCTION(cairo_surface_create_for_rectangle);
ZEND_FUNCTION(cairo_surface_create_observer);
ZEND_FUNCTION(cairo_surface_observer_elapsed);
ZEND_FUNCTION(cairo_device_observer_elapsed);
ZEND_FUNCTION(cairo_device_observer_paint_elapsed);
ZEND_FUNCTION(cairo_device_observer_mask_elapsed);
ZEND_FUNCTION(cairo_device_observer_fill_elapsed);
ZEND_FUNCTION(cairo_device_observer_stroke_elapsed);
ZEND_FUNCTION(cairo_device_observer_glyphs_elapsed);
ZEND_FUNCTION(cairo_surface_reference);
ZEND_FUNCTION(cairo_surface_finish);
ZEND_FUNCTION(cairo_surface_get_device);
ZEND_FUNCTION(cairo_surface_get_reference_count);
ZEND_FUNCTION(cairo_surface_status);
ZEND_FUNCTION(cairo_surface_get_type);
ZEND_FUNCTION(cairo_surface_get_content);
ZEND_FUNCTION(cairo_surface_write_to_png);
ZEND_FUNCTION(cairo_surface_supports_mime_type);
ZEND_FUNCTION(cairo_surface_get_font_options);
ZEND_FUNCTION(cairo_surface_flush);
ZEND_FUNCTION(cairo_surface_mark_dirty);
ZEND_FUNCTION(cairo_surface_mark_dirty_rectangle);
ZEND_FUNCTION(cairo_surface_get_device_scale);
ZEND_FUNCTION(cairo_surface_set_device_offset);
ZEND_FUNCTION(cairo_surface_get_device_offset);
ZEND_FUNCTION(cairo_surface_set_fallback_resolution);
ZEND_FUNCTION(cairo_surface_get_fallback_resolution);
ZEND_FUNCTION(cairo_surface_copy_page);
ZEND_FUNCTION(cairo_surface_show_page);
ZEND_FUNCTION(cairo_surface_has_show_text_glyphs);
ZEND_FUNCTION(cairo_image_surface_create);
ZEND_FUNCTION(cairo_format_stride_for_width);
ZEND_FUNCTION(cairo_image_surface_get_format);
ZEND_FUNCTION(cairo_image_surface_get_width);
ZEND_FUNCTION(cairo_image_surface_get_height);
ZEND_FUNCTION(cairo_image_surface_get_stride);
ZEND_FUNCTION(cairo_image_surface_create_from_png);
ZEND_FUNCTION(cairo_recording_surface_create);
ZEND_FUNCTION(cairo_recording_surface_ink_extents);
ZEND_FUNCTION(cairo_recording_surface_get_extents);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_surface_destroy, arginfo_cairo_surface_destroy)
	ZEND_FE(cairo_device_destroy, arginfo_cairo_device_destroy)
	ZEND_FE(cairo_surface_set_user_data, arginfo_cairo_surface_set_user_data)
	ZEND_FE(cairo_surface_get_user_data, arginfo_cairo_surface_get_user_data)
	ZEND_FE(cairo_device_set_user_data, arginfo_cairo_device_set_user_data)
	ZEND_FE(cairo_device_get_user_data, arginfo_cairo_device_get_user_data)
	ZEND_FE(cairo_surface_observer_add_paint_callback, arginfo_cairo_surface_observer_add_paint_callback)
	ZEND_FE(cairo_surface_observer_add_mask_callback, arginfo_cairo_surface_observer_add_mask_callback)
	ZEND_FE(cairo_surface_observer_add_fill_callback, arginfo_cairo_surface_observer_add_fill_callback)
	ZEND_FE(cairo_surface_observer_add_stroke_callback, arginfo_cairo_surface_observer_add_stroke_callback)
	ZEND_FE(cairo_surface_observer_add_glyphs_callback, arginfo_cairo_surface_observer_add_glyphs_callback)
	ZEND_FE(cairo_surface_observer_add_flush_callback, arginfo_cairo_surface_observer_add_flush_callback)
	ZEND_FE(cairo_surface_observer_add_finish_callback, arginfo_cairo_surface_observer_add_finish_callback)
	ZEND_FE(cairo_surface_observer_print, arginfo_cairo_surface_observer_print)
	ZEND_FE(cairo_device_observer_print, arginfo_cairo_device_observer_print)
	ZEND_FE(cairo_surface_write_to_png_stream, arginfo_cairo_surface_write_to_png_stream)
	ZEND_FE(cairo_image_surface_create_from_png_stream, arginfo_cairo_image_surface_create_from_png_stream)
	ZEND_FE(cairo_surface_set_mime_data, arginfo_cairo_surface_set_mime_data)
	ZEND_FE(cairo_surface_get_mime_data, arginfo_cairo_surface_get_mime_data)
	ZEND_FE(cairo_image_surface_create_for_data, arginfo_cairo_image_surface_create_for_data)
	ZEND_FE(cairo_image_surface_get_data, arginfo_cairo_image_surface_get_data)
	ZEND_FE(cairo_surface_unmap_image, arginfo_cairo_surface_unmap_image)
	ZEND_FE(cairo_device_acquire, arginfo_cairo_device_acquire)
	ZEND_FE(cairo_device_release, arginfo_cairo_device_release)
	ZEND_FE(cairo_surface_set_device_scale, arginfo_cairo_surface_set_device_scale)
	ZEND_FE(cairo_device_to_user, arginfo_cairo_device_to_user)
	ZEND_FE(cairo_device_to_user_distance, arginfo_cairo_device_to_user_distance)
	ZEND_FE(cairo_device_reference, arginfo_cairo_device_reference)
	ZEND_FE(cairo_device_get_type, arginfo_cairo_device_get_type)
	ZEND_FE(cairo_device_status, arginfo_cairo_device_status)
	ZEND_FE(cairo_device_flush, arginfo_cairo_device_flush)
	ZEND_FE(cairo_device_finish, arginfo_cairo_device_finish)
	ZEND_FE(cairo_device_get_reference_count, arginfo_cairo_device_get_reference_count)
	ZEND_FE(cairo_surface_create_similar, arginfo_cairo_surface_create_similar)
	ZEND_FE(cairo_surface_create_similar_image, arginfo_cairo_surface_create_similar_image)
	ZEND_FE(cairo_surface_map_to_image, arginfo_cairo_surface_map_to_image)
	ZEND_FE(cairo_surface_create_for_rectangle, arginfo_cairo_surface_create_for_rectangle)
	ZEND_FE(cairo_surface_create_observer, arginfo_cairo_surface_create_observer)
	ZEND_FE(cairo_surface_observer_elapsed, arginfo_cairo_surface_observer_elapsed)
	ZEND_FE(cairo_device_observer_elapsed, arginfo_cairo_device_observer_elapsed)
	ZEND_FE(cairo_device_observer_paint_elapsed, arginfo_cairo_device_observer_paint_elapsed)
	ZEND_FE(cairo_device_observer_mask_elapsed, arginfo_cairo_device_observer_mask_elapsed)
	ZEND_FE(cairo_device_observer_fill_elapsed, arginfo_cairo_device_observer_fill_elapsed)
	ZEND_FE(cairo_device_observer_stroke_elapsed, arginfo_cairo_device_observer_stroke_elapsed)
	ZEND_FE(cairo_device_observer_glyphs_elapsed, arginfo_cairo_device_observer_glyphs_elapsed)
	ZEND_FE(cairo_surface_reference, arginfo_cairo_surface_reference)
	ZEND_FE(cairo_surface_finish, arginfo_cairo_surface_finish)
	ZEND_FE(cairo_surface_get_device, arginfo_cairo_surface_get_device)
	ZEND_FE(cairo_surface_get_reference_count, arginfo_cairo_surface_get_reference_count)
	ZEND_FE(cairo_surface_status, arginfo_cairo_surface_status)
	ZEND_FE(cairo_surface_get_type, arginfo_cairo_surface_get_type)
	ZEND_FE(cairo_surface_get_content, arginfo_cairo_surface_get_content)
	ZEND_FE(cairo_surface_write_to_png, arginfo_cairo_surface_write_to_png)
	ZEND_FE(cairo_surface_supports_mime_type, arginfo_cairo_surface_supports_mime_type)
	ZEND_FE(cairo_surface_get_font_options, arginfo_cairo_surface_get_font_options)
	ZEND_FE(cairo_surface_flush, arginfo_cairo_surface_flush)
	ZEND_FE(cairo_surface_mark_dirty, arginfo_cairo_surface_mark_dirty)
	ZEND_FE(cairo_surface_mark_dirty_rectangle, arginfo_cairo_surface_mark_dirty_rectangle)
	ZEND_FE(cairo_surface_get_device_scale, arginfo_cairo_surface_get_device_scale)
	ZEND_FE(cairo_surface_set_device_offset, arginfo_cairo_surface_set_device_offset)
	ZEND_FE(cairo_surface_get_device_offset, arginfo_cairo_surface_get_device_offset)
	ZEND_FE(cairo_surface_set_fallback_resolution, arginfo_cairo_surface_set_fallback_resolution)
	ZEND_FE(cairo_surface_get_fallback_resolution, arginfo_cairo_surface_get_fallback_resolution)
	ZEND_FE(cairo_surface_copy_page, arginfo_cairo_surface_copy_page)
	ZEND_FE(cairo_surface_show_page, arginfo_cairo_surface_show_page)
	ZEND_FE(cairo_surface_has_show_text_glyphs, arginfo_cairo_surface_has_show_text_glyphs)
	ZEND_FE(cairo_image_surface_create, arginfo_cairo_image_surface_create)
	ZEND_FE(cairo_format_stride_for_width, arginfo_cairo_format_stride_for_width)
	ZEND_FE(cairo_image_surface_get_format, arginfo_cairo_image_surface_get_format)
	ZEND_FE(cairo_image_surface_get_width, arginfo_cairo_image_surface_get_width)
	ZEND_FE(cairo_image_surface_get_height, arginfo_cairo_image_surface_get_height)
	ZEND_FE(cairo_image_surface_get_stride, arginfo_cairo_image_surface_get_stride)
	ZEND_FE(cairo_image_surface_create_from_png, arginfo_cairo_image_surface_create_from_png)
	ZEND_FE(cairo_recording_surface_create, arginfo_cairo_recording_surface_create)
	ZEND_FE(cairo_recording_surface_ink_extents, arginfo_cairo_recording_surface_ink_extents)
	ZEND_FE(cairo_recording_surface_get_extents, arginfo_cairo_recording_surface_get_extents)
	ZEND_FE_END
};

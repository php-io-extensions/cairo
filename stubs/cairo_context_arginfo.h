/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 67c5da8fe4a1dae711bf6f88e68030dbdc98f377 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_user_data, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, destroy, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_get_user_data, 0, 2, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_dash, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, dashes, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, num_dashes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_get_dash, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(1, dashes, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, offset, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_copy_path, 0, 1, cairo_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_copy_path_flat arginfo_cairo_copy_path

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_append_path, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, path, cairo_path_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_path_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, cairo_path_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_copy_clip_rectangle_list, 0, 1, cairo_rectangle_list_t, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_rectangle_list_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, rectangle_list, cairo_rectangle_list_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_push_group_with_content, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, content, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_create, 0, 1, cairo_t, 1)
	ZEND_ARG_OBJ_INFO(0, target, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_reference, 0, 1, cairo_t, 1)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_get_reference_count, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_save arginfo_cairo_destroy

#define arginfo_cairo_restore arginfo_cairo_destroy

#define arginfo_cairo_push_group arginfo_cairo_destroy

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pop_group, 0, 1, cairo_pattern_t, 1)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_pop_group_to_source arginfo_cairo_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_operator, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, op, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_source, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, source, cairo_pattern_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_source_rgb, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_source_rgba, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, alpha, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_source_surface, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_tolerance, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, tolerance, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_antialias, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, antialias, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_fill_rule, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, fill_rule, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_line_width, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_hairline, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, set_hairline, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_line_cap, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, line_cap, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_line_join, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, line_join, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_set_miter_limit, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, limit, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_translate, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, tx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_scale, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, sx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, sy, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_rotate, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, angle, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_transform, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_set_matrix arginfo_cairo_transform

#define arginfo_cairo_identity_matrix arginfo_cairo_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_user_to_device, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(1, x, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_user_to_device_distance, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(1, dx, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, dy, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_new_path arginfo_cairo_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_move_to, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_new_sub_path arginfo_cairo_destroy

#define arginfo_cairo_line_to arginfo_cairo_move_to

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_curve_to, 0, 7, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, x1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, x2, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y2, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, x3, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y3, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_arc, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, xc, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, yc, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, radius, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, angle1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, angle2, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_arc_negative arginfo_cairo_arc

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_rel_move_to, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, dx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, dy, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_rel_line_to arginfo_cairo_rel_move_to

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_rel_curve_to, 0, 7, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, dx1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, dy1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, dx2, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, dy2, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, dx3, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, dy3, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_rectangle, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_close_path arginfo_cairo_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_path_extents, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(1, x1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, x2, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y2, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_paint arginfo_cairo_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_paint_with_alpha, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, alpha, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mask, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mask_surface, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
	ZEND_ARG_TYPE_INFO(0, surface_x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, surface_y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_stroke arginfo_cairo_destroy

#define arginfo_cairo_stroke_preserve arginfo_cairo_destroy

#define arginfo_cairo_fill arginfo_cairo_destroy

#define arginfo_cairo_fill_preserve arginfo_cairo_destroy

#define arginfo_cairo_copy_page arginfo_cairo_destroy

#define arginfo_cairo_show_page arginfo_cairo_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_in_stroke, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_in_fill arginfo_cairo_in_stroke

#define arginfo_cairo_in_clip arginfo_cairo_in_stroke

#define arginfo_cairo_stroke_extents arginfo_cairo_path_extents

#define arginfo_cairo_fill_extents arginfo_cairo_path_extents

#define arginfo_cairo_reset_clip arginfo_cairo_destroy

#define arginfo_cairo_clip arginfo_cairo_destroy

#define arginfo_cairo_clip_preserve arginfo_cairo_destroy

#define arginfo_cairo_clip_extents arginfo_cairo_path_extents

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_tag_begin, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, tag_name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, attributes, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_tag_end, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
	ZEND_ARG_TYPE_INFO(0, tag_name, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_get_operator arginfo_cairo_get_reference_count

#define arginfo_cairo_get_source arginfo_cairo_pop_group

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_get_tolerance, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_get_antialias arginfo_cairo_get_reference_count

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_has_current_point, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_get_current_point arginfo_cairo_user_to_device

#define arginfo_cairo_get_fill_rule arginfo_cairo_get_reference_count

#define arginfo_cairo_get_line_width arginfo_cairo_get_tolerance

#define arginfo_cairo_get_hairline arginfo_cairo_has_current_point

#define arginfo_cairo_get_line_cap arginfo_cairo_get_reference_count

#define arginfo_cairo_get_line_join arginfo_cairo_get_reference_count

#define arginfo_cairo_get_miter_limit arginfo_cairo_get_tolerance

#define arginfo_cairo_get_dash_count arginfo_cairo_get_reference_count

#define arginfo_cairo_get_matrix arginfo_cairo_transform

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_get_target, 0, 1, cairo_surface_t, 1)
	ZEND_ARG_OBJ_INFO(0, cr, cairo_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_get_group_target arginfo_cairo_get_target

#define arginfo_cairo_status arginfo_cairo_get_reference_count

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_status_to_string, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, status, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_destroy);
ZEND_FUNCTION(cairo_set_user_data);
ZEND_FUNCTION(cairo_get_user_data);
ZEND_FUNCTION(cairo_set_dash);
ZEND_FUNCTION(cairo_get_dash);
ZEND_FUNCTION(cairo_copy_path);
ZEND_FUNCTION(cairo_copy_path_flat);
ZEND_FUNCTION(cairo_append_path);
ZEND_FUNCTION(cairo_path_destroy);
ZEND_FUNCTION(cairo_copy_clip_rectangle_list);
ZEND_FUNCTION(cairo_rectangle_list_destroy);
ZEND_FUNCTION(cairo_push_group_with_content);
ZEND_FUNCTION(cairo_create);
ZEND_FUNCTION(cairo_reference);
ZEND_FUNCTION(cairo_get_reference_count);
ZEND_FUNCTION(cairo_save);
ZEND_FUNCTION(cairo_restore);
ZEND_FUNCTION(cairo_push_group);
ZEND_FUNCTION(cairo_pop_group);
ZEND_FUNCTION(cairo_pop_group_to_source);
ZEND_FUNCTION(cairo_set_operator);
ZEND_FUNCTION(cairo_set_source);
ZEND_FUNCTION(cairo_set_source_rgb);
ZEND_FUNCTION(cairo_set_source_rgba);
ZEND_FUNCTION(cairo_set_source_surface);
ZEND_FUNCTION(cairo_set_tolerance);
ZEND_FUNCTION(cairo_set_antialias);
ZEND_FUNCTION(cairo_set_fill_rule);
ZEND_FUNCTION(cairo_set_line_width);
ZEND_FUNCTION(cairo_set_hairline);
ZEND_FUNCTION(cairo_set_line_cap);
ZEND_FUNCTION(cairo_set_line_join);
ZEND_FUNCTION(cairo_set_miter_limit);
ZEND_FUNCTION(cairo_translate);
ZEND_FUNCTION(cairo_scale);
ZEND_FUNCTION(cairo_rotate);
ZEND_FUNCTION(cairo_transform);
ZEND_FUNCTION(cairo_set_matrix);
ZEND_FUNCTION(cairo_identity_matrix);
ZEND_FUNCTION(cairo_user_to_device);
ZEND_FUNCTION(cairo_user_to_device_distance);
ZEND_FUNCTION(cairo_new_path);
ZEND_FUNCTION(cairo_move_to);
ZEND_FUNCTION(cairo_new_sub_path);
ZEND_FUNCTION(cairo_line_to);
ZEND_FUNCTION(cairo_curve_to);
ZEND_FUNCTION(cairo_arc);
ZEND_FUNCTION(cairo_arc_negative);
ZEND_FUNCTION(cairo_rel_move_to);
ZEND_FUNCTION(cairo_rel_line_to);
ZEND_FUNCTION(cairo_rel_curve_to);
ZEND_FUNCTION(cairo_rectangle);
ZEND_FUNCTION(cairo_close_path);
ZEND_FUNCTION(cairo_path_extents);
ZEND_FUNCTION(cairo_paint);
ZEND_FUNCTION(cairo_paint_with_alpha);
ZEND_FUNCTION(cairo_mask);
ZEND_FUNCTION(cairo_mask_surface);
ZEND_FUNCTION(cairo_stroke);
ZEND_FUNCTION(cairo_stroke_preserve);
ZEND_FUNCTION(cairo_fill);
ZEND_FUNCTION(cairo_fill_preserve);
ZEND_FUNCTION(cairo_copy_page);
ZEND_FUNCTION(cairo_show_page);
ZEND_FUNCTION(cairo_in_stroke);
ZEND_FUNCTION(cairo_in_fill);
ZEND_FUNCTION(cairo_in_clip);
ZEND_FUNCTION(cairo_stroke_extents);
ZEND_FUNCTION(cairo_fill_extents);
ZEND_FUNCTION(cairo_reset_clip);
ZEND_FUNCTION(cairo_clip);
ZEND_FUNCTION(cairo_clip_preserve);
ZEND_FUNCTION(cairo_clip_extents);
ZEND_FUNCTION(cairo_tag_begin);
ZEND_FUNCTION(cairo_tag_end);
ZEND_FUNCTION(cairo_get_operator);
ZEND_FUNCTION(cairo_get_source);
ZEND_FUNCTION(cairo_get_tolerance);
ZEND_FUNCTION(cairo_get_antialias);
ZEND_FUNCTION(cairo_has_current_point);
ZEND_FUNCTION(cairo_get_current_point);
ZEND_FUNCTION(cairo_get_fill_rule);
ZEND_FUNCTION(cairo_get_line_width);
ZEND_FUNCTION(cairo_get_hairline);
ZEND_FUNCTION(cairo_get_line_cap);
ZEND_FUNCTION(cairo_get_line_join);
ZEND_FUNCTION(cairo_get_miter_limit);
ZEND_FUNCTION(cairo_get_dash_count);
ZEND_FUNCTION(cairo_get_matrix);
ZEND_FUNCTION(cairo_get_target);
ZEND_FUNCTION(cairo_get_group_target);
ZEND_FUNCTION(cairo_status);
ZEND_FUNCTION(cairo_status_to_string);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_destroy, arginfo_cairo_destroy)
	ZEND_FE(cairo_set_user_data, arginfo_cairo_set_user_data)
	ZEND_FE(cairo_get_user_data, arginfo_cairo_get_user_data)
	ZEND_FE(cairo_set_dash, arginfo_cairo_set_dash)
	ZEND_FE(cairo_get_dash, arginfo_cairo_get_dash)
	ZEND_FE(cairo_copy_path, arginfo_cairo_copy_path)
	ZEND_FE(cairo_copy_path_flat, arginfo_cairo_copy_path_flat)
	ZEND_FE(cairo_append_path, arginfo_cairo_append_path)
	ZEND_FE(cairo_path_destroy, arginfo_cairo_path_destroy)
	ZEND_FE(cairo_copy_clip_rectangle_list, arginfo_cairo_copy_clip_rectangle_list)
	ZEND_FE(cairo_rectangle_list_destroy, arginfo_cairo_rectangle_list_destroy)
	ZEND_FE(cairo_push_group_with_content, arginfo_cairo_push_group_with_content)
	ZEND_FE(cairo_create, arginfo_cairo_create)
	ZEND_FE(cairo_reference, arginfo_cairo_reference)
	ZEND_FE(cairo_get_reference_count, arginfo_cairo_get_reference_count)
	ZEND_FE(cairo_save, arginfo_cairo_save)
	ZEND_FE(cairo_restore, arginfo_cairo_restore)
	ZEND_FE(cairo_push_group, arginfo_cairo_push_group)
	ZEND_FE(cairo_pop_group, arginfo_cairo_pop_group)
	ZEND_FE(cairo_pop_group_to_source, arginfo_cairo_pop_group_to_source)
	ZEND_FE(cairo_set_operator, arginfo_cairo_set_operator)
	ZEND_FE(cairo_set_source, arginfo_cairo_set_source)
	ZEND_FE(cairo_set_source_rgb, arginfo_cairo_set_source_rgb)
	ZEND_FE(cairo_set_source_rgba, arginfo_cairo_set_source_rgba)
	ZEND_FE(cairo_set_source_surface, arginfo_cairo_set_source_surface)
	ZEND_FE(cairo_set_tolerance, arginfo_cairo_set_tolerance)
	ZEND_FE(cairo_set_antialias, arginfo_cairo_set_antialias)
	ZEND_FE(cairo_set_fill_rule, arginfo_cairo_set_fill_rule)
	ZEND_FE(cairo_set_line_width, arginfo_cairo_set_line_width)
	ZEND_FE(cairo_set_hairline, arginfo_cairo_set_hairline)
	ZEND_FE(cairo_set_line_cap, arginfo_cairo_set_line_cap)
	ZEND_FE(cairo_set_line_join, arginfo_cairo_set_line_join)
	ZEND_FE(cairo_set_miter_limit, arginfo_cairo_set_miter_limit)
	ZEND_FE(cairo_translate, arginfo_cairo_translate)
	ZEND_FE(cairo_scale, arginfo_cairo_scale)
	ZEND_FE(cairo_rotate, arginfo_cairo_rotate)
	ZEND_FE(cairo_transform, arginfo_cairo_transform)
	ZEND_FE(cairo_set_matrix, arginfo_cairo_set_matrix)
	ZEND_FE(cairo_identity_matrix, arginfo_cairo_identity_matrix)
	ZEND_FE(cairo_user_to_device, arginfo_cairo_user_to_device)
	ZEND_FE(cairo_user_to_device_distance, arginfo_cairo_user_to_device_distance)
	ZEND_FE(cairo_new_path, arginfo_cairo_new_path)
	ZEND_FE(cairo_move_to, arginfo_cairo_move_to)
	ZEND_FE(cairo_new_sub_path, arginfo_cairo_new_sub_path)
	ZEND_FE(cairo_line_to, arginfo_cairo_line_to)
	ZEND_FE(cairo_curve_to, arginfo_cairo_curve_to)
	ZEND_FE(cairo_arc, arginfo_cairo_arc)
	ZEND_FE(cairo_arc_negative, arginfo_cairo_arc_negative)
	ZEND_FE(cairo_rel_move_to, arginfo_cairo_rel_move_to)
	ZEND_FE(cairo_rel_line_to, arginfo_cairo_rel_line_to)
	ZEND_FE(cairo_rel_curve_to, arginfo_cairo_rel_curve_to)
	ZEND_FE(cairo_rectangle, arginfo_cairo_rectangle)
	ZEND_FE(cairo_close_path, arginfo_cairo_close_path)
	ZEND_FE(cairo_path_extents, arginfo_cairo_path_extents)
	ZEND_FE(cairo_paint, arginfo_cairo_paint)
	ZEND_FE(cairo_paint_with_alpha, arginfo_cairo_paint_with_alpha)
	ZEND_FE(cairo_mask, arginfo_cairo_mask)
	ZEND_FE(cairo_mask_surface, arginfo_cairo_mask_surface)
	ZEND_FE(cairo_stroke, arginfo_cairo_stroke)
	ZEND_FE(cairo_stroke_preserve, arginfo_cairo_stroke_preserve)
	ZEND_FE(cairo_fill, arginfo_cairo_fill)
	ZEND_FE(cairo_fill_preserve, arginfo_cairo_fill_preserve)
	ZEND_FE(cairo_copy_page, arginfo_cairo_copy_page)
	ZEND_FE(cairo_show_page, arginfo_cairo_show_page)
	ZEND_FE(cairo_in_stroke, arginfo_cairo_in_stroke)
	ZEND_FE(cairo_in_fill, arginfo_cairo_in_fill)
	ZEND_FE(cairo_in_clip, arginfo_cairo_in_clip)
	ZEND_FE(cairo_stroke_extents, arginfo_cairo_stroke_extents)
	ZEND_FE(cairo_fill_extents, arginfo_cairo_fill_extents)
	ZEND_FE(cairo_reset_clip, arginfo_cairo_reset_clip)
	ZEND_FE(cairo_clip, arginfo_cairo_clip)
	ZEND_FE(cairo_clip_preserve, arginfo_cairo_clip_preserve)
	ZEND_FE(cairo_clip_extents, arginfo_cairo_clip_extents)
	ZEND_FE(cairo_tag_begin, arginfo_cairo_tag_begin)
	ZEND_FE(cairo_tag_end, arginfo_cairo_tag_end)
	ZEND_FE(cairo_get_operator, arginfo_cairo_get_operator)
	ZEND_FE(cairo_get_source, arginfo_cairo_get_source)
	ZEND_FE(cairo_get_tolerance, arginfo_cairo_get_tolerance)
	ZEND_FE(cairo_get_antialias, arginfo_cairo_get_antialias)
	ZEND_FE(cairo_has_current_point, arginfo_cairo_has_current_point)
	ZEND_FE(cairo_get_current_point, arginfo_cairo_get_current_point)
	ZEND_FE(cairo_get_fill_rule, arginfo_cairo_get_fill_rule)
	ZEND_FE(cairo_get_line_width, arginfo_cairo_get_line_width)
	ZEND_FE(cairo_get_hairline, arginfo_cairo_get_hairline)
	ZEND_FE(cairo_get_line_cap, arginfo_cairo_get_line_cap)
	ZEND_FE(cairo_get_line_join, arginfo_cairo_get_line_join)
	ZEND_FE(cairo_get_miter_limit, arginfo_cairo_get_miter_limit)
	ZEND_FE(cairo_get_dash_count, arginfo_cairo_get_dash_count)
	ZEND_FE(cairo_get_matrix, arginfo_cairo_get_matrix)
	ZEND_FE(cairo_get_target, arginfo_cairo_get_target)
	ZEND_FE(cairo_get_group_target, arginfo_cairo_get_group_target)
	ZEND_FE(cairo_status, arginfo_cairo_status)
	ZEND_FE(cairo_status_to_string, arginfo_cairo_status_to_string)
	ZEND_FE_END
};

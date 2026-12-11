/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: cc80e7b42affd4045d847e62357965073f9cfa92 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_set_user_data, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, destroy, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_get_user_data, 0, 2, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_OBJ_INFO(0, key, cairo_user_data_key_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_get_surface, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(1, surface, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_mesh_pattern_get_path, 0, 2, cairo_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, patch_num, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pattern_create_raster_source, 0, 4, cairo_pattern_t, 1)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, content, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_raster_source_pattern_set_callback_data, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_raster_source_pattern_get_callback_data, 0, 1, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_raster_source_pattern_set_acquire, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, acquire, IS_CALLABLE, 1)
	ZEND_ARG_TYPE_INFO(0, release, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_raster_source_pattern_get_acquire, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(1, acquire, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, release, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_raster_source_pattern_set_snapshot, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, snapshot, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_raster_source_pattern_get_snapshot, 0, 1, IS_CALLABLE, 1)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_raster_source_pattern_set_copy, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, copy, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

#define arginfo_cairo_raster_source_pattern_get_copy arginfo_cairo_raster_source_pattern_get_snapshot

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_raster_source_pattern_set_finish, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, finish, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

#define arginfo_cairo_raster_source_pattern_get_finish arginfo_cairo_raster_source_pattern_get_snapshot

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_set_dither, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, dither, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_get_dither, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pattern_create_rgb, 0, 3, cairo_pattern_t, 1)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pattern_create_rgba, 0, 4, cairo_pattern_t, 1)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, alpha, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pattern_create_for_surface, 0, 1, cairo_pattern_t, 1)
	ZEND_ARG_OBJ_INFO(0, surface, cairo_surface_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pattern_create_linear, 0, 4, cairo_pattern_t, 1)
	ZEND_ARG_TYPE_INFO(0, x0, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y0, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, x1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y1, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pattern_create_radial, 0, 6, cairo_pattern_t, 1)
	ZEND_ARG_TYPE_INFO(0, cx0, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, cy0, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, radius0, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, cx1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, cy1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, radius1, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pattern_create_mesh, 0, 0, cairo_pattern_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_cairo_pattern_reference, 0, 1, cairo_pattern_t, 1)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_pattern_get_reference_count arginfo_cairo_pattern_get_dither

#define arginfo_cairo_pattern_status arginfo_cairo_pattern_get_dither

#define arginfo_cairo_pattern_get_type arginfo_cairo_pattern_get_dither

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_add_color_stop_rgb, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_add_color_stop_rgba, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, alpha, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_mesh_pattern_begin_patch arginfo_cairo_pattern_destroy

#define arginfo_cairo_mesh_pattern_end_patch arginfo_cairo_pattern_destroy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mesh_pattern_curve_to, 0, 7, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, x1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, x2, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y2, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, x3, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y3, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mesh_pattern_line_to, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_mesh_pattern_move_to arginfo_cairo_mesh_pattern_line_to

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mesh_pattern_set_control_point, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, point_num, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mesh_pattern_set_corner_color_rgb, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, corner_num, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mesh_pattern_set_corner_color_rgba, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, corner_num, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, alpha, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_set_matrix, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, cairo_matrix_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_pattern_get_matrix arginfo_cairo_pattern_set_matrix

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_set_extend, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, extend, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_pattern_get_extend arginfo_cairo_pattern_get_dither

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_set_filter, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, filter, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_pattern_get_filter arginfo_cairo_pattern_get_dither

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_get_rgba, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(1, red, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, green, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, blue, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, alpha, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_get_color_stop_rgba, 0, 7, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, offset, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, red, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, green, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, blue, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, alpha, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_get_color_stop_count, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(1, count, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_get_linear_points, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(1, x0, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y0, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, x1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y1, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_pattern_get_radial_circles, 0, 7, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(1, x0, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y0, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, r0, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, x1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, r1, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_cairo_mesh_pattern_get_patch_count arginfo_cairo_pattern_get_color_stop_count

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mesh_pattern_get_corner_color_rgba, 0, 7, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, patch_num, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, corner_num, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, red, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, green, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, blue, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, alpha, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_cairo_mesh_pattern_get_control_point, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, cairo_pattern_t, 0)
	ZEND_ARG_TYPE_INFO(0, patch_num, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, point_num, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, x, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, y, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(cairo_pattern_destroy);
ZEND_FUNCTION(cairo_pattern_set_user_data);
ZEND_FUNCTION(cairo_pattern_get_user_data);
ZEND_FUNCTION(cairo_pattern_get_surface);
ZEND_FUNCTION(cairo_mesh_pattern_get_path);
ZEND_FUNCTION(cairo_pattern_create_raster_source);
ZEND_FUNCTION(cairo_raster_source_pattern_set_callback_data);
ZEND_FUNCTION(cairo_raster_source_pattern_get_callback_data);
ZEND_FUNCTION(cairo_raster_source_pattern_set_acquire);
ZEND_FUNCTION(cairo_raster_source_pattern_get_acquire);
ZEND_FUNCTION(cairo_raster_source_pattern_set_snapshot);
ZEND_FUNCTION(cairo_raster_source_pattern_get_snapshot);
ZEND_FUNCTION(cairo_raster_source_pattern_set_copy);
ZEND_FUNCTION(cairo_raster_source_pattern_get_copy);
ZEND_FUNCTION(cairo_raster_source_pattern_set_finish);
ZEND_FUNCTION(cairo_raster_source_pattern_get_finish);
ZEND_FUNCTION(cairo_pattern_set_dither);
ZEND_FUNCTION(cairo_pattern_get_dither);
ZEND_FUNCTION(cairo_pattern_create_rgb);
ZEND_FUNCTION(cairo_pattern_create_rgba);
ZEND_FUNCTION(cairo_pattern_create_for_surface);
ZEND_FUNCTION(cairo_pattern_create_linear);
ZEND_FUNCTION(cairo_pattern_create_radial);
ZEND_FUNCTION(cairo_pattern_create_mesh);
ZEND_FUNCTION(cairo_pattern_reference);
ZEND_FUNCTION(cairo_pattern_get_reference_count);
ZEND_FUNCTION(cairo_pattern_status);
ZEND_FUNCTION(cairo_pattern_get_type);
ZEND_FUNCTION(cairo_pattern_add_color_stop_rgb);
ZEND_FUNCTION(cairo_pattern_add_color_stop_rgba);
ZEND_FUNCTION(cairo_mesh_pattern_begin_patch);
ZEND_FUNCTION(cairo_mesh_pattern_end_patch);
ZEND_FUNCTION(cairo_mesh_pattern_curve_to);
ZEND_FUNCTION(cairo_mesh_pattern_line_to);
ZEND_FUNCTION(cairo_mesh_pattern_move_to);
ZEND_FUNCTION(cairo_mesh_pattern_set_control_point);
ZEND_FUNCTION(cairo_mesh_pattern_set_corner_color_rgb);
ZEND_FUNCTION(cairo_mesh_pattern_set_corner_color_rgba);
ZEND_FUNCTION(cairo_pattern_set_matrix);
ZEND_FUNCTION(cairo_pattern_get_matrix);
ZEND_FUNCTION(cairo_pattern_set_extend);
ZEND_FUNCTION(cairo_pattern_get_extend);
ZEND_FUNCTION(cairo_pattern_set_filter);
ZEND_FUNCTION(cairo_pattern_get_filter);
ZEND_FUNCTION(cairo_pattern_get_rgba);
ZEND_FUNCTION(cairo_pattern_get_color_stop_rgba);
ZEND_FUNCTION(cairo_pattern_get_color_stop_count);
ZEND_FUNCTION(cairo_pattern_get_linear_points);
ZEND_FUNCTION(cairo_pattern_get_radial_circles);
ZEND_FUNCTION(cairo_mesh_pattern_get_patch_count);
ZEND_FUNCTION(cairo_mesh_pattern_get_corner_color_rgba);
ZEND_FUNCTION(cairo_mesh_pattern_get_control_point);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(cairo_pattern_destroy, arginfo_cairo_pattern_destroy)
	ZEND_FE(cairo_pattern_set_user_data, arginfo_cairo_pattern_set_user_data)
	ZEND_FE(cairo_pattern_get_user_data, arginfo_cairo_pattern_get_user_data)
	ZEND_FE(cairo_pattern_get_surface, arginfo_cairo_pattern_get_surface)
	ZEND_FE(cairo_mesh_pattern_get_path, arginfo_cairo_mesh_pattern_get_path)
	ZEND_FE(cairo_pattern_create_raster_source, arginfo_cairo_pattern_create_raster_source)
	ZEND_FE(cairo_raster_source_pattern_set_callback_data, arginfo_cairo_raster_source_pattern_set_callback_data)
	ZEND_FE(cairo_raster_source_pattern_get_callback_data, arginfo_cairo_raster_source_pattern_get_callback_data)
	ZEND_FE(cairo_raster_source_pattern_set_acquire, arginfo_cairo_raster_source_pattern_set_acquire)
	ZEND_FE(cairo_raster_source_pattern_get_acquire, arginfo_cairo_raster_source_pattern_get_acquire)
	ZEND_FE(cairo_raster_source_pattern_set_snapshot, arginfo_cairo_raster_source_pattern_set_snapshot)
	ZEND_FE(cairo_raster_source_pattern_get_snapshot, arginfo_cairo_raster_source_pattern_get_snapshot)
	ZEND_FE(cairo_raster_source_pattern_set_copy, arginfo_cairo_raster_source_pattern_set_copy)
	ZEND_FE(cairo_raster_source_pattern_get_copy, arginfo_cairo_raster_source_pattern_get_copy)
	ZEND_FE(cairo_raster_source_pattern_set_finish, arginfo_cairo_raster_source_pattern_set_finish)
	ZEND_FE(cairo_raster_source_pattern_get_finish, arginfo_cairo_raster_source_pattern_get_finish)
	ZEND_FE(cairo_pattern_set_dither, arginfo_cairo_pattern_set_dither)
	ZEND_FE(cairo_pattern_get_dither, arginfo_cairo_pattern_get_dither)
	ZEND_FE(cairo_pattern_create_rgb, arginfo_cairo_pattern_create_rgb)
	ZEND_FE(cairo_pattern_create_rgba, arginfo_cairo_pattern_create_rgba)
	ZEND_FE(cairo_pattern_create_for_surface, arginfo_cairo_pattern_create_for_surface)
	ZEND_FE(cairo_pattern_create_linear, arginfo_cairo_pattern_create_linear)
	ZEND_FE(cairo_pattern_create_radial, arginfo_cairo_pattern_create_radial)
	ZEND_FE(cairo_pattern_create_mesh, arginfo_cairo_pattern_create_mesh)
	ZEND_FE(cairo_pattern_reference, arginfo_cairo_pattern_reference)
	ZEND_FE(cairo_pattern_get_reference_count, arginfo_cairo_pattern_get_reference_count)
	ZEND_FE(cairo_pattern_status, arginfo_cairo_pattern_status)
	ZEND_FE(cairo_pattern_get_type, arginfo_cairo_pattern_get_type)
	ZEND_FE(cairo_pattern_add_color_stop_rgb, arginfo_cairo_pattern_add_color_stop_rgb)
	ZEND_FE(cairo_pattern_add_color_stop_rgba, arginfo_cairo_pattern_add_color_stop_rgba)
	ZEND_FE(cairo_mesh_pattern_begin_patch, arginfo_cairo_mesh_pattern_begin_patch)
	ZEND_FE(cairo_mesh_pattern_end_patch, arginfo_cairo_mesh_pattern_end_patch)
	ZEND_FE(cairo_mesh_pattern_curve_to, arginfo_cairo_mesh_pattern_curve_to)
	ZEND_FE(cairo_mesh_pattern_line_to, arginfo_cairo_mesh_pattern_line_to)
	ZEND_FE(cairo_mesh_pattern_move_to, arginfo_cairo_mesh_pattern_move_to)
	ZEND_FE(cairo_mesh_pattern_set_control_point, arginfo_cairo_mesh_pattern_set_control_point)
	ZEND_FE(cairo_mesh_pattern_set_corner_color_rgb, arginfo_cairo_mesh_pattern_set_corner_color_rgb)
	ZEND_FE(cairo_mesh_pattern_set_corner_color_rgba, arginfo_cairo_mesh_pattern_set_corner_color_rgba)
	ZEND_FE(cairo_pattern_set_matrix, arginfo_cairo_pattern_set_matrix)
	ZEND_FE(cairo_pattern_get_matrix, arginfo_cairo_pattern_get_matrix)
	ZEND_FE(cairo_pattern_set_extend, arginfo_cairo_pattern_set_extend)
	ZEND_FE(cairo_pattern_get_extend, arginfo_cairo_pattern_get_extend)
	ZEND_FE(cairo_pattern_set_filter, arginfo_cairo_pattern_set_filter)
	ZEND_FE(cairo_pattern_get_filter, arginfo_cairo_pattern_get_filter)
	ZEND_FE(cairo_pattern_get_rgba, arginfo_cairo_pattern_get_rgba)
	ZEND_FE(cairo_pattern_get_color_stop_rgba, arginfo_cairo_pattern_get_color_stop_rgba)
	ZEND_FE(cairo_pattern_get_color_stop_count, arginfo_cairo_pattern_get_color_stop_count)
	ZEND_FE(cairo_pattern_get_linear_points, arginfo_cairo_pattern_get_linear_points)
	ZEND_FE(cairo_pattern_get_radial_circles, arginfo_cairo_pattern_get_radial_circles)
	ZEND_FE(cairo_mesh_pattern_get_patch_count, arginfo_cairo_mesh_pattern_get_patch_count)
	ZEND_FE(cairo_mesh_pattern_get_corner_color_rgba, arginfo_cairo_mesh_pattern_get_corner_color_rgba)
	ZEND_FE(cairo_mesh_pattern_get_control_point, arginfo_cairo_mesh_pattern_get_control_point)
	ZEND_FE_END
};

/* cairo.h: the drawing context, cairo_t, and its paths, clips, sources and state. */

#include "runtime.h"
#include "../stubs/cairo_context_arginfo.h"

ZEND_FUNCTION(cairo_destroy)
{
	zval *z_cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_cr);
}

ZEND_FUNCTION(cairo_set_user_data)
{
	zval *z_cr, *key, *user_data;
	zend_fcall_info destroy = empty_fcall_info;
	zend_fcall_info_cache destroy_cache = empty_fcall_info_cache;
	cairo_t *cr;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
		Z_PARAM_ZVAL(user_data)
		Z_PARAM_FUNC_OR_NULL(destroy, destroy_cache)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_user_data_rec(key, user_data, &destroy);
	RETURN_LONG(phpcairo_user_data_status(cairo_set_user_data(cr, phpcairo_user_data_key(key), rec, phpcairo_user_data_destroy(rec)), rec));
}

ZEND_FUNCTION(cairo_get_user_data)
{
	zval *z_cr, *key;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_user_data_value(return_value, cairo_get_user_data(cr, phpcairo_user_data_key(key)));
}

ZEND_FUNCTION(cairo_set_dash)
{
	zval *z_cr;
	HashTable *dashes;
	zend_long num_dashes;
	double offset;
	cairo_t *cr;
	double *values;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ARRAY_HT(dashes)
		Z_PARAM_LONG(num_dashes)
		Z_PARAM_DOUBLE(offset)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	values = phpcairo_doubles_in(dashes, (int) num_dashes);
	cairo_set_dash(cr, values, (int) num_dashes, offset);
	if (values != NULL) {
		efree(values);
	}
}

ZEND_FUNCTION(cairo_get_dash)
{
	zval *z_cr, *z_dashes, *z_offset;
	cairo_t *cr;
	double *dashes = NULL;
	double offset;
	int count;
	zval list;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_dashes)
		Z_PARAM_ZVAL(z_offset)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* The C caller's array has cairo_get_dash_count() elements. */
	count = cairo_get_dash_count(cr);
	if (count > 0) {
		dashes = safe_emalloc((size_t) count, sizeof(double), 0);
	}
	offset = phpcairo_get_double(z_offset);
	cairo_get_dash(cr, dashes, &offset);
	array_init_size(&list, count > 0 ? (uint32_t) count : 0);
	for (int i = 0; i < count; i++) {
		add_next_index_double(&list, dashes[i]);
	}
	if (dashes != NULL) {
		efree(dashes);
	}
	ZEND_TRY_ASSIGN_REF_ARR(z_dashes, Z_ARR(list));
	phpcairo_set_double(z_offset, offset);
}

ZEND_FUNCTION(cairo_copy_path)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_path_new(return_value, cairo_copy_path(cr), true);
}

ZEND_FUNCTION(cairo_copy_path_flat)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_path_new(return_value, cairo_copy_path_flat(cr), true);
}

ZEND_FUNCTION(cairo_append_path)
{
	zval *z_cr, *z_path;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_path, phpcairo_ce_cairo_path_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_append_path(cr, phpcairo_ptr(z_path));
}

ZEND_FUNCTION(cairo_path_destroy)
{
	zval *z_path;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_path, phpcairo_ce_cairo_path_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_path);
}

ZEND_FUNCTION(cairo_copy_clip_rectangle_list)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_record(return_value, cairo_copy_clip_rectangle_list(cr), phpcairo_ce_cairo_rectangle_list_t, true);
}

ZEND_FUNCTION(cairo_rectangle_list_destroy)
{
	zval *z_list;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_list, phpcairo_ce_cairo_rectangle_list_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_list);
}

ZEND_FUNCTION(cairo_push_group_with_content)
{
	zval *z_cr;
	cairo_t *cr;
	zend_long content;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_LONG(content)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* cairo makes the group's surface without checking the content; any other value reaches an assert in
	 * _cairo_format_from_content (cairo-image-surface.c:705). A context in error returns first. */
	if (!PHPCAIRO_PROBE_OFF("cairo-group-content") && cairo_status(cr) == CAIRO_STATUS_SUCCESS
		&& content != CAIRO_CONTENT_COLOR && content != CAIRO_CONTENT_ALPHA && content != CAIRO_CONTENT_COLOR_ALPHA) {
		zend_argument_value_error(2, "must be CAIRO_CONTENT_COLOR, CAIRO_CONTENT_ALPHA or CAIRO_CONTENT_COLOR_ALPHA"); /* binding:cairo-group-content */
		RETURN_THROWS();
	}
	cairo_push_group_with_content(cr, (cairo_content_t) content);
}

ZEND_FUNCTION(cairo_create)
{
	zval *z_target;
	cairo_surface_t *target;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_target, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	target = phpcairo_ptr(z_target);
	cairo_t *result = cairo_create(target);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_t);
}

ZEND_FUNCTION(cairo_reference)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_ptr(z_cr);
	cairo_t *result = cairo_reference(cr);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_t);
}

ZEND_FUNCTION(cairo_get_reference_count)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_ptr(z_cr);
	zend_long result = (zend_long) cairo_get_reference_count(cr);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_save)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_save(cr);
}

ZEND_FUNCTION(cairo_restore)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_restore(cr);
}

ZEND_FUNCTION(cairo_push_group)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_push_group(cr);
}

ZEND_FUNCTION(cairo_pop_group)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_t *result = cairo_pop_group(cr);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_pop_group_to_source)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pop_group_to_source(cr);
}

ZEND_FUNCTION(cairo_set_operator)
{
	zval *z_cr;
	cairo_t *cr;
	zend_long op;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_LONG(op)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_operator(cr, (cairo_operator_t) op);
}

ZEND_FUNCTION(cairo_set_source)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_source;
	cairo_pattern_t *source;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_source, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	source = phpcairo_ptr(z_source);
	cairo_set_source(cr, source);
}

ZEND_FUNCTION(cairo_set_source_rgb)
{
	zval *z_cr;
	cairo_t *cr;
	double red;
	double green;
	double blue;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_source_rgb(cr, red, green, blue);
}

ZEND_FUNCTION(cairo_set_source_rgba)
{
	zval *z_cr;
	cairo_t *cr;
	double red;
	double green;
	double blue;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_source_rgba(cr, red, green, blue, alpha);
}

ZEND_FUNCTION(cairo_set_source_surface)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_surface;
	cairo_surface_t *surface;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	surface = phpcairo_ptr(z_surface);
	cairo_set_source_surface(cr, surface, x, y);
}

ZEND_FUNCTION(cairo_set_tolerance)
{
	zval *z_cr;
	cairo_t *cr;
	double tolerance;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(tolerance)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_tolerance(cr, tolerance);
}

ZEND_FUNCTION(cairo_set_antialias)
{
	zval *z_cr;
	cairo_t *cr;
	zend_long antialias;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_LONG(antialias)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_antialias(cr, (cairo_antialias_t) antialias);
}

ZEND_FUNCTION(cairo_set_fill_rule)
{
	zval *z_cr;
	cairo_t *cr;
	zend_long fill_rule;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_LONG(fill_rule)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_fill_rule(cr, (cairo_fill_rule_t) fill_rule);
}

ZEND_FUNCTION(cairo_set_line_width)
{
	zval *z_cr;
	cairo_t *cr;
	double width;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(width)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_line_width(cr, width);
}

ZEND_FUNCTION(cairo_set_hairline)
{
	zval *z_cr;
	cairo_t *cr;
	bool set_hairline;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_BOOL(set_hairline)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_hairline(cr, (cairo_bool_t) set_hairline);
}

ZEND_FUNCTION(cairo_set_line_cap)
{
	zval *z_cr;
	cairo_t *cr;
	zend_long line_cap;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_LONG(line_cap)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_line_cap(cr, (cairo_line_cap_t) line_cap);
}

ZEND_FUNCTION(cairo_set_line_join)
{
	zval *z_cr;
	cairo_t *cr;
	zend_long line_join;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_LONG(line_join)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_line_join(cr, (cairo_line_join_t) line_join);
}

ZEND_FUNCTION(cairo_set_miter_limit)
{
	zval *z_cr;
	cairo_t *cr;
	double limit;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(limit)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_miter_limit(cr, limit);
}

ZEND_FUNCTION(cairo_translate)
{
	zval *z_cr;
	cairo_t *cr;
	double tx;
	double ty;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(tx)
		Z_PARAM_DOUBLE(ty)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_translate(cr, tx, ty);
}

ZEND_FUNCTION(cairo_scale)
{
	zval *z_cr;
	cairo_t *cr;
	double sx;
	double sy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(sx)
		Z_PARAM_DOUBLE(sy)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_scale(cr, sx, sy);
}

ZEND_FUNCTION(cairo_rotate)
{
	zval *z_cr;
	cairo_t *cr;
	double angle;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(angle)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_rotate(cr, angle);
}

ZEND_FUNCTION(cairo_transform)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_transform(cr, &matrix);
}

ZEND_FUNCTION(cairo_set_matrix)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_set_matrix(cr, &matrix);
}

ZEND_FUNCTION(cairo_identity_matrix)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_identity_matrix(cr);
}

ZEND_FUNCTION(cairo_user_to_device)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_x;
	double x;
	zval *z_y;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_x)
		Z_PARAM_ZVAL(z_y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x = phpcairo_get_double(z_x);
	y = phpcairo_get_double(z_y);
	cairo_user_to_device(cr, &x, &y);
	phpcairo_set_double(z_x, x);
	phpcairo_set_double(z_y, y);
}

ZEND_FUNCTION(cairo_user_to_device_distance)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_dx;
	double dx;
	zval *z_dy;
	double dy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_dx)
		Z_PARAM_ZVAL(z_dy)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	dx = phpcairo_get_double(z_dx);
	dy = phpcairo_get_double(z_dy);
	cairo_user_to_device_distance(cr, &dx, &dy);
	phpcairo_set_double(z_dx, dx);
	phpcairo_set_double(z_dy, dy);
}

ZEND_FUNCTION(cairo_new_path)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_new_path(cr);
}

ZEND_FUNCTION(cairo_move_to)
{
	zval *z_cr;
	cairo_t *cr;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_move_to(cr, x, y);
}

ZEND_FUNCTION(cairo_new_sub_path)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_new_sub_path(cr);
}

ZEND_FUNCTION(cairo_line_to)
{
	zval *z_cr;
	cairo_t *cr;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_line_to(cr, x, y);
}

ZEND_FUNCTION(cairo_curve_to)
{
	zval *z_cr;
	cairo_t *cr;
	double x1;
	double y1;
	double x2;
	double y2;
	double x3;
	double y3;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(x1)
		Z_PARAM_DOUBLE(y1)
		Z_PARAM_DOUBLE(x2)
		Z_PARAM_DOUBLE(y2)
		Z_PARAM_DOUBLE(x3)
		Z_PARAM_DOUBLE(y3)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_curve_to(cr, x1, y1, x2, y2, x3, y3);
}

ZEND_FUNCTION(cairo_arc)
{
	zval *z_cr;
	cairo_t *cr;
	double xc;
	double yc;
	double radius;
	double angle1;
	double angle2;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(xc)
		Z_PARAM_DOUBLE(yc)
		Z_PARAM_DOUBLE(radius)
		Z_PARAM_DOUBLE(angle1)
		Z_PARAM_DOUBLE(angle2)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_arc(cr, xc, yc, radius, angle1, angle2);
}

ZEND_FUNCTION(cairo_arc_negative)
{
	zval *z_cr;
	cairo_t *cr;
	double xc;
	double yc;
	double radius;
	double angle1;
	double angle2;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(xc)
		Z_PARAM_DOUBLE(yc)
		Z_PARAM_DOUBLE(radius)
		Z_PARAM_DOUBLE(angle1)
		Z_PARAM_DOUBLE(angle2)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_arc_negative(cr, xc, yc, radius, angle1, angle2);
}

ZEND_FUNCTION(cairo_rel_move_to)
{
	zval *z_cr;
	cairo_t *cr;
	double dx;
	double dy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(dx)
		Z_PARAM_DOUBLE(dy)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_rel_move_to(cr, dx, dy);
}

ZEND_FUNCTION(cairo_rel_line_to)
{
	zval *z_cr;
	cairo_t *cr;
	double dx;
	double dy;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(dx)
		Z_PARAM_DOUBLE(dy)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_rel_line_to(cr, dx, dy);
}

ZEND_FUNCTION(cairo_rel_curve_to)
{
	zval *z_cr;
	cairo_t *cr;
	double dx1;
	double dy1;
	double dx2;
	double dy2;
	double dx3;
	double dy3;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(dx1)
		Z_PARAM_DOUBLE(dy1)
		Z_PARAM_DOUBLE(dx2)
		Z_PARAM_DOUBLE(dy2)
		Z_PARAM_DOUBLE(dx3)
		Z_PARAM_DOUBLE(dy3)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_rel_curve_to(cr, dx1, dy1, dx2, dy2, dx3, dy3);
}

ZEND_FUNCTION(cairo_rectangle)
{
	zval *z_cr;
	cairo_t *cr;
	double x;
	double y;
	double width;
	double height;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
		Z_PARAM_DOUBLE(width)
		Z_PARAM_DOUBLE(height)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_rectangle(cr, x, y, width, height);
}

ZEND_FUNCTION(cairo_close_path)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_close_path(cr);
}

ZEND_FUNCTION(cairo_path_extents)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_x1;
	double x1;
	zval *z_y1;
	double y1;
	zval *z_x2;
	double x2;
	zval *z_y2;
	double y2;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_x1)
		Z_PARAM_ZVAL(z_y1)
		Z_PARAM_ZVAL(z_x2)
		Z_PARAM_ZVAL(z_y2)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x1 = phpcairo_get_double(z_x1);
	y1 = phpcairo_get_double(z_y1);
	x2 = phpcairo_get_double(z_x2);
	y2 = phpcairo_get_double(z_y2);
	cairo_path_extents(cr, &x1, &y1, &x2, &y2);
	phpcairo_set_double(z_x1, x1);
	phpcairo_set_double(z_y1, y1);
	phpcairo_set_double(z_x2, x2);
	phpcairo_set_double(z_y2, y2);
}

ZEND_FUNCTION(cairo_paint)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_paint(cr);
}

ZEND_FUNCTION(cairo_paint_with_alpha)
{
	zval *z_cr;
	cairo_t *cr;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_paint_with_alpha(cr, alpha);
}

ZEND_FUNCTION(cairo_mask)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_pattern;
	cairo_pattern_t *pattern;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_pattern, phpcairo_ce_cairo_pattern_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	pattern = phpcairo_ptr(z_pattern);
	cairo_mask(cr, pattern);
}

ZEND_FUNCTION(cairo_mask_surface)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_surface;
	cairo_surface_t *surface;
	double surface_x;
	double surface_y;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_DOUBLE(surface_x)
		Z_PARAM_DOUBLE(surface_y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	surface = phpcairo_ptr(z_surface);
	cairo_mask_surface(cr, surface, surface_x, surface_y);
}

ZEND_FUNCTION(cairo_stroke)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_stroke(cr);
}

ZEND_FUNCTION(cairo_stroke_preserve)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_stroke_preserve(cr);
}

ZEND_FUNCTION(cairo_fill)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_fill(cr);
}

ZEND_FUNCTION(cairo_fill_preserve)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_fill_preserve(cr);
}

ZEND_FUNCTION(cairo_copy_page)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_copy_page(cr);
}

ZEND_FUNCTION(cairo_show_page)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_show_page(cr);
}

ZEND_FUNCTION(cairo_in_stroke)
{
	zval *z_cr;
	cairo_t *cr;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_in_stroke(cr, x, y);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_in_fill)
{
	zval *z_cr;
	cairo_t *cr;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_in_fill(cr, x, y);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_in_clip)
{
	zval *z_cr;
	cairo_t *cr;
	double x;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_in_clip(cr, x, y);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_stroke_extents)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_x1;
	double x1;
	zval *z_y1;
	double y1;
	zval *z_x2;
	double x2;
	zval *z_y2;
	double y2;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_x1)
		Z_PARAM_ZVAL(z_y1)
		Z_PARAM_ZVAL(z_x2)
		Z_PARAM_ZVAL(z_y2)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x1 = phpcairo_get_double(z_x1);
	y1 = phpcairo_get_double(z_y1);
	x2 = phpcairo_get_double(z_x2);
	y2 = phpcairo_get_double(z_y2);
	cairo_stroke_extents(cr, &x1, &y1, &x2, &y2);
	phpcairo_set_double(z_x1, x1);
	phpcairo_set_double(z_y1, y1);
	phpcairo_set_double(z_x2, x2);
	phpcairo_set_double(z_y2, y2);
}

ZEND_FUNCTION(cairo_fill_extents)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_x1;
	double x1;
	zval *z_y1;
	double y1;
	zval *z_x2;
	double x2;
	zval *z_y2;
	double y2;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_x1)
		Z_PARAM_ZVAL(z_y1)
		Z_PARAM_ZVAL(z_x2)
		Z_PARAM_ZVAL(z_y2)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x1 = phpcairo_get_double(z_x1);
	y1 = phpcairo_get_double(z_y1);
	x2 = phpcairo_get_double(z_x2);
	y2 = phpcairo_get_double(z_y2);
	cairo_fill_extents(cr, &x1, &y1, &x2, &y2);
	phpcairo_set_double(z_x1, x1);
	phpcairo_set_double(z_y1, y1);
	phpcairo_set_double(z_x2, x2);
	phpcairo_set_double(z_y2, y2);
}

ZEND_FUNCTION(cairo_reset_clip)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_reset_clip(cr);
}

ZEND_FUNCTION(cairo_clip)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_clip(cr);
}

ZEND_FUNCTION(cairo_clip_preserve)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_clip_preserve(cr);
}

ZEND_FUNCTION(cairo_clip_extents)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_x1;
	double x1;
	zval *z_y1;
	double y1;
	zval *z_x2;
	double x2;
	zval *z_y2;
	double y2;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_x1)
		Z_PARAM_ZVAL(z_y1)
		Z_PARAM_ZVAL(z_x2)
		Z_PARAM_ZVAL(z_y2)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x1 = phpcairo_get_double(z_x1);
	y1 = phpcairo_get_double(z_y1);
	x2 = phpcairo_get_double(z_x2);
	y2 = phpcairo_get_double(z_y2);
	cairo_clip_extents(cr, &x1, &y1, &x2, &y2);
	phpcairo_set_double(z_x1, x1);
	phpcairo_set_double(z_y1, y1);
	phpcairo_set_double(z_x2, x2);
	phpcairo_set_double(z_y2, y2);
}

ZEND_FUNCTION(cairo_tag_begin)
{
	zval *z_cr;
	cairo_t *cr;
	zend_string *tag_name;
	zend_string *attributes = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_STR(tag_name)
		Z_PARAM_STR_OR_NULL(attributes)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_tag_begin(cr, ZSTR_VAL(tag_name), attributes != NULL ? ZSTR_VAL(attributes) : NULL);
}

ZEND_FUNCTION(cairo_tag_end)
{
	zval *z_cr;
	cairo_t *cr;
	zend_string *tag_name;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_STR(tag_name)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_tag_end(cr, ZSTR_VAL(tag_name));
}

ZEND_FUNCTION(cairo_get_operator)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_get_operator(cr);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_get_source)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_t *result = cairo_get_source(cr);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_get_tolerance)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_get_tolerance(cr);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_get_antialias)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_get_antialias(cr);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_has_current_point)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_has_current_point(cr);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_get_current_point)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_x;
	double x;
	zval *z_y;
	double y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_x)
		Z_PARAM_ZVAL(z_y)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	x = phpcairo_get_double(z_x);
	y = phpcairo_get_double(z_y);
	cairo_get_current_point(cr, &x, &y);
	phpcairo_set_double(z_x, x);
	phpcairo_set_double(z_y, y);
}

ZEND_FUNCTION(cairo_get_fill_rule)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_get_fill_rule(cr);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_get_line_width)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_get_line_width(cr);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_get_hairline)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_get_hairline(cr);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_get_line_cap)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_get_line_cap(cr);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_get_line_join)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_get_line_join(cr);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_get_miter_limit)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	double result = cairo_get_miter_limit(cr);
	RETVAL_DOUBLE(result);
}

ZEND_FUNCTION(cairo_get_dash_count)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_get_dash_count(cr);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_get_matrix)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_get_matrix(cr, &matrix);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_get_target)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_get_target(cr);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_get_group_target)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_get_group_target(cr);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_status)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_status(cr);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_status_to_string)
{
	zend_long status;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(status)
	ZEND_PARSE_PARAMETERS_END();

	const char *result = cairo_status_to_string((cairo_status_t) status);
	if (result != NULL) {
		RETVAL_STRING(result);
	} else {
		RETVAL_NULL();
	}
}

void phpcairo_register_context(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

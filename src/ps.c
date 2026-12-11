/* cairo-ps.h: PostScript surfaces. */

#include "runtime.h"
#include "cairo-ps.h"
#include "../stubs/cairo_ps_arginfo.h"

ZEND_FUNCTION(cairo_ps_surface_create_for_stream)
{
	zval *closure;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	double width_in_points, height_in_points;
	phpcairo_rec *rec = NULL;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
		Z_PARAM_ZVAL(closure)
		Z_PARAM_DOUBLE(width_in_points)
		Z_PARAM_DOUBLE(height_in_points)
	ZEND_PARSE_PARAMETERS_END();

	/* A null write_func is C's NULL: cairo writes nowhere. */
	if (ZEND_FCI_INITIALIZED(fci)) {
		rec = phpcairo_stream_rec(&fci.function_name, closure);
	}
	surface = cairo_ps_surface_create_for_stream(rec != NULL ? phpcairo_write_trampoline : NULL, rec, width_in_points, height_in_points);
	if (rec != NULL) {
		phpcairo_surface_keep(surface, rec);
	}
	phpcairo_adopt(return_value, surface, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_ps_get_levels)
{
	zval *z_levels, *z_num_levels;
	cairo_ps_level_t const *levels = NULL;
	int num_levels = 0;
	zval list;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(z_levels)
		Z_PARAM_ZVAL(z_num_levels)
	ZEND_PARSE_PARAMETERS_END();

	cairo_ps_get_levels(&levels, &num_levels);
	array_init_size(&list, num_levels > 0 ? (uint32_t) num_levels : 0);
	for (int i = 0; levels != NULL && i < num_levels; i++) {
		add_next_index_long(&list, levels[i]);
	}
	ZEND_TRY_ASSIGN_REF_ARR(z_levels, Z_ARR(list));
	phpcairo_set_long(z_num_levels, num_levels);
}

ZEND_FUNCTION(cairo_ps_surface_create)
{
	zend_string *filename = NULL;
	double width_in_points;
	double height_in_points;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_PATH_STR_OR_NULL(filename)
		Z_PARAM_DOUBLE(width_in_points)
		Z_PARAM_DOUBLE(height_in_points)
	ZEND_PARSE_PARAMETERS_END();

	if (filename != NULL && php_check_open_basedir(ZSTR_VAL(filename))) {
		RETURN_NULL();
	}
	cairo_surface_t *result = cairo_ps_surface_create(filename != NULL ? ZSTR_VAL(filename) : NULL, width_in_points, height_in_points);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_ps_surface_restrict_to_level)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zend_long level;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_LONG(level)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_ps_surface_restrict_to_level(surface, (cairo_ps_level_t) level);
}

ZEND_FUNCTION(cairo_ps_level_to_string)
{
	zend_long level;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(level)
	ZEND_PARSE_PARAMETERS_END();

	const char *result = cairo_ps_level_to_string((cairo_ps_level_t) level);
	if (result != NULL) {
		RETVAL_STRING(result);
	} else {
		RETVAL_NULL();
	}
}

ZEND_FUNCTION(cairo_ps_surface_set_eps)
{
	zval *z_surface;
	cairo_surface_t *surface;
	bool eps;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_BOOL(eps)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_ps_surface_set_eps(surface, (cairo_bool_t) eps);
}

ZEND_FUNCTION(cairo_ps_surface_get_eps)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	bool result = cairo_ps_surface_get_eps(surface);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_ps_surface_set_size)
{
	zval *z_surface;
	cairo_surface_t *surface;
	double width_in_points;
	double height_in_points;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_DOUBLE(width_in_points)
		Z_PARAM_DOUBLE(height_in_points)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_ps_surface_set_size(surface, width_in_points, height_in_points);
}

ZEND_FUNCTION(cairo_ps_surface_dsc_comment)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zend_string *comment = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_STR_OR_NULL(comment)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_ps_surface_dsc_comment(surface, comment != NULL ? ZSTR_VAL(comment) : NULL);
}

ZEND_FUNCTION(cairo_ps_surface_dsc_begin_setup)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_ps_surface_dsc_begin_setup(surface);
}

ZEND_FUNCTION(cairo_ps_surface_dsc_begin_page_setup)
{
	zval *z_surface;
	cairo_surface_t *surface;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_ps_surface_dsc_begin_page_setup(surface);
}

void phpcairo_register_ps(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

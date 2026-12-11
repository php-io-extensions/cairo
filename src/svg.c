/* cairo-svg.h: SVG surfaces. */

#include "runtime.h"
#include "cairo-svg.h"
#include "../stubs/cairo_svg_arginfo.h"

ZEND_FUNCTION(cairo_svg_surface_create_for_stream)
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
	surface = cairo_svg_surface_create_for_stream(rec != NULL ? phpcairo_write_trampoline : NULL, rec, width_in_points, height_in_points);
	if (rec != NULL) {
		phpcairo_surface_keep(surface, rec);
	}
	phpcairo_adopt(return_value, surface, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_svg_get_versions)
{
	zval *z_versions, *z_num_versions;
	cairo_svg_version_t const *versions = NULL;
	int num_versions = 0;
	zval list;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(z_versions)
		Z_PARAM_ZVAL(z_num_versions)
	ZEND_PARSE_PARAMETERS_END();

	cairo_svg_get_versions(&versions, &num_versions);
	array_init_size(&list, num_versions > 0 ? (uint32_t) num_versions : 0);
	for (int i = 0; versions != NULL && i < num_versions; i++) {
		add_next_index_long(&list, versions[i]);
	}
	ZEND_TRY_ASSIGN_REF_ARR(z_versions, Z_ARR(list));
	phpcairo_set_long(z_num_versions, num_versions);
}

ZEND_FUNCTION(cairo_svg_surface_create)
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
	cairo_surface_t *result = cairo_svg_surface_create(filename != NULL ? ZSTR_VAL(filename) : NULL, width_in_points, height_in_points);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_svg_surface_restrict_to_version)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zend_long version;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_LONG(version)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_svg_surface_restrict_to_version(surface, (cairo_svg_version_t) version);
}

ZEND_FUNCTION(cairo_svg_version_to_string)
{
	zend_long version;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(version)
	ZEND_PARSE_PARAMETERS_END();

	const char *result = cairo_svg_version_to_string((cairo_svg_version_t) version);
	if (result != NULL) {
		RETVAL_STRING(result);
	} else {
		RETVAL_NULL();
	}
}

ZEND_FUNCTION(cairo_svg_surface_set_document_unit)
{
	zval *z_surface;
	cairo_surface_t *surface;
	zend_long unit;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_LONG(unit)
	ZEND_PARSE_PARAMETERS_END();

	surface = phpcairo_live(z_surface, 1);
	if (surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_svg_surface_set_document_unit(surface, (cairo_svg_unit_t) unit);
}

ZEND_FUNCTION(cairo_svg_surface_get_document_unit)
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
	zend_long result = (zend_long) cairo_svg_surface_get_document_unit(surface);
	RETVAL_LONG(result);
}

void phpcairo_register_svg(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

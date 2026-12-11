/* cairo-tee.h: tee surfaces. */

#include "runtime.h"
#include "cairo-tee.h"
#include "../stubs/cairo_tee_arginfo.h"

ZEND_FUNCTION(cairo_tee_surface_create)
{
	zval *z_primary;
	cairo_surface_t *primary;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_primary, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	primary = phpcairo_live(z_primary, 1);
	if (primary == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_tee_surface_create(primary);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_surface_t);
}

ZEND_FUNCTION(cairo_tee_surface_add)
{
	zval *z_abstract_surface;
	cairo_surface_t *abstract_surface;
	zval *z_target;
	cairo_surface_t *target;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OBJECT_OF_CLASS(z_target, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_surface = phpcairo_live(z_abstract_surface, 1);
	if (abstract_surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	target = phpcairo_live(z_target, 2);
	if (target == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_tee_surface_add(abstract_surface, target);
}

ZEND_FUNCTION(cairo_tee_surface_remove)
{
	zval *z_abstract_surface;
	cairo_surface_t *abstract_surface;
	zval *z_target;
	cairo_surface_t *target;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_OBJECT_OF_CLASS(z_target, phpcairo_ce_cairo_surface_t)
	ZEND_PARSE_PARAMETERS_END();

	abstract_surface = phpcairo_live(z_abstract_surface, 1);
	if (abstract_surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	target = phpcairo_ptr(z_target);
	cairo_tee_surface_remove(abstract_surface, target);
}

ZEND_FUNCTION(cairo_tee_surface_index)
{
	zval *z_abstract_surface;
	cairo_surface_t *abstract_surface;
	zend_long index;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_abstract_surface, phpcairo_ce_cairo_surface_t)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();

	abstract_surface = phpcairo_live(z_abstract_surface, 1);
	if (abstract_surface == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_surface_t *result = cairo_tee_surface_index(abstract_surface, (unsigned int) index);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_surface_t);
}

void phpcairo_register_tee(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

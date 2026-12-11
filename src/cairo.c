/*
 * cairo: 1:1 bindings of cairo 1.18.6, compiled into the extension with pixman 0.46.4 as its image
 * backend. Functions, handles, structs and constants keep their C names.
 */

#include "runtime.h"
#include "ext/standard/info.h"

static PHP_GINIT_FUNCTION(cairo)
{
#if defined(COMPILE_DL_CAIRO) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	cairo_globals->live = NULL;
	cairo_globals->pending = NULL;
}

PHP_MINIT_FUNCTION(cairo)
{
#if defined(COMPILE_DL_CAIRO) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
#ifdef PHPCAIRO_PROBES
	/* A probe build: env PHPCAIRO_PROBE_OFF=<site id> turns that kept refusal off (tests/Probes). */
	REGISTER_BOOL_CONSTANT("PHPCAIRO_PROBES", true, CONST_PERSISTENT);
#endif
	phpcairo_rec_lock_init();
	phpcairo_held_init();
	phpcairo_register_version(module_number);
	phpcairo_register_types(module_number);
	phpcairo_register_context(module_number);
	phpcairo_register_text(module_number);
	phpcairo_register_surface(module_number);
	phpcairo_register_pattern(module_number);
	phpcairo_register_matrix(module_number);
	phpcairo_register_region(module_number);
	phpcairo_register_pdf(module_number);
	phpcairo_register_ps(module_number);
	phpcairo_register_svg(module_number);
	phpcairo_register_script(module_number);
	phpcairo_register_tee(module_number);
	phpcairo_register_ft(module_number);

	return SUCCESS;
}

PHP_MSHUTDOWN_FUNCTION(cairo)
{
	phpcairo_held_destroy();
	phpcairo_rec_lock_destroy();

	return SUCCESS;
}

PHP_RINIT_FUNCTION(cairo)
{
#if defined(COMPILE_DL_CAIRO) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

/* Request end: the PHP values cairo still holds through records are released; cairo frees the records later. */
PHP_RSHUTDOWN_FUNCTION(cairo)
{
	phpcairo_rec_shutdown();

	return SUCCESS;
}

PHP_MINFO_FUNCTION(cairo)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "cairo support", "enabled");
	php_info_print_table_row(2, "Version", PHP_CAIRO_VERSION);
	php_info_print_table_row(2, "cairo version", cairo_version_string());
	php_info_print_table_row(2, "cairo commit", PHP_CAIRO_UPSTREAM_COMMIT);
	php_info_print_table_row(2, "pixman commit", PHP_CAIRO_PIXMAN_UPSTREAM_COMMIT);
	php_info_print_table_end();
}

zend_module_entry cairo_module_entry = {
	STANDARD_MODULE_HEADER,
	"cairo",
	NULL,
	PHP_MINIT(cairo),
	PHP_MSHUTDOWN(cairo),
	PHP_RINIT(cairo),
	PHP_RSHUTDOWN(cairo),
	PHP_MINFO(cairo),
	PHP_CAIRO_VERSION,
	PHP_MODULE_GLOBALS(cairo),
	PHP_GINIT(cairo),
	NULL,
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_CAIRO
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(cairo)
#endif

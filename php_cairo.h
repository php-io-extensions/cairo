#ifndef PHP_CAIRO_H
#define PHP_CAIRO_H

extern zend_module_entry cairo_module_entry;
#define phpext_cairo_ptr &cairo_module_entry

#define PHP_CAIRO_VERSION "0.11.0"

/* cairo tag 1.18.6. A newer library lands only by replacing lib/cairo/ from a published tag. */
#define PHP_CAIRO_UPSTREAM_COMMIT "018b3424a10ecd37450360f21454ecf0f3007e17"

/* pixman tag pixman-0.46.4, cairo's image backend, vendored under lib/pixman/. */
#define PHP_CAIRO_PIXMAN_UPSTREAM_COMMIT "9cc163c9da0fb4da430641715313d95a6ec466d9"

#if defined(ZTS) && defined(COMPILE_DL_CAIRO)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif

PHP_ARG_ENABLE([cairo],
  [whether to enable cairo support],
  [AS_HELP_STRING([--enable-cairo], [Enable the cairo bindings])],
  [no])

PHP_ARG_ENABLE([cairo-probes],
  [whether to build the cairo probe switch],
  [AS_HELP_STRING([--enable-cairo-probes],
    [Build the PHPCAIRO_PROBE_OFF switch that tests/Probes drives: env PHPCAIRO_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_CAIRO" != "no"; then
  if test "$PHP_CAIRO_PROBES" != "no"; then
    AC_DEFINE([PHPCAIRO_PROBES], [1], [Kept refusal sites can be turned off through env PHPCAIRO_PROBE_OFF])
  fi

  dnl The system's cairo, the one Pango, GTK and the system's pixman share, so a cairo_t, surface
  dnl or font face crosses to any of them by address. 1.18.0 (Ubuntu 24.04) is the floor: the
  dnl 1.18 series declares every function this binding exposes from 1.18.0 on. cairo-ft brings
  dnl the system FreeType and fontconfig that ext-freetype and ext-fontconfig bind.
  PKG_CHECK_MODULES([CAIRO], [cairo >= 1.18.0 cairo-png cairo-ft cairo-pdf cairo-ps cairo-svg cairo-script cairo-tee])
  PHP_EVAL_INCLINE([$CAIRO_CFLAGS])
  PHP_EVAL_LIBLINE([$CAIRO_LIBS], [CAIRO_SHARED_LIBADD])
  PHP_SUBST([CAIRO_SHARED_LIBADD])

  PHP_NEW_EXTENSION([cairo],
    [src/cairo.c src/runtime.c src/version.c src/context.c src/text.c src/surface.c src/pattern.c src/matrix.c src/region.c src/pdf.c src/ps.c src/svg.c src/script.c src/tee.c src/ft.c],
    [$ext_shared],,
    [-std=gnu17 -DZEND_ENABLE_STATIC_TSRMLS_CACHE=1])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi

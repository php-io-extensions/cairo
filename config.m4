PHP_ARG_ENABLE([cairo],
  [whether to enable cairo support],
  [AS_HELP_STRING([--enable-cairo], [Enable the cairo 1.18.6 bindings])],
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

  dnl cairo's font backends and its PNG, PDF and PostScript code use the system's FreeType,
  dnl fontconfig, libpng and zlib, the same libraries ext-freetype and ext-fontconfig bind, so
  dnl an FT_Face or FcPattern from either is one cairo can use. freetype2 26.1.20 is FreeType
  dnl 2.13.2, the floor src/cairo-config/config.h relies on; the others are cairo's own floors.
  PKG_CHECK_MODULES([CAIRO_DEPS], [freetype2 >= 26.1.20 fontconfig >= 2.13.0 libpng >= 1.4.0 zlib])
  PHP_EVAL_LIBLINE([$CAIRO_DEPS_LIBS], [CAIRO_SHARED_LIBADD])

  dnl The binding's own C.
  cairo_glue=" \
    src/cairo.c src/runtime.c src/version.c src/context.c src/text.c src/surface.c src/pattern.c \
    src/matrix.c src/region.c src/pdf.c src/ps.c src/svg.c src/script.c src/tee.c src/ft.c"

  PHP_NEW_EXTENSION([cairo], [$cairo_glue], [$ext_shared],,
    [-std=gnu17 -fvisibility=hidden -DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -I$ext_srcdir/src/cairo-include -I$ext_srcdir/lib/cairo/src $CAIRO_DEPS_CFLAGS])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])

  dnl cairo 1.18.6: src/meson.build's cairo_sources plus the sources of the features this
  dnl module builds (png, ft, script, ps, pdf, svg, tee). lib/cairo is never edited.
  cairo_lib=" \
    cairo-analysis-surface.c cairo-arc.c cairo-array.c cairo-atomic.c cairo-base64-stream.c \
    cairo-base85-stream.c cairo-bentley-ottmann-rectangular.c cairo-bentley-ottmann-rectilinear.c \
    cairo-bentley-ottmann.c cairo-botor-scan-converter.c cairo-boxes-intersect.c cairo-boxes.c \
    cairo-cache.c cairo-clip-boxes.c cairo-clip-polygon.c cairo-clip-region.c cairo-clip-surface.c \
    cairo-clip-tor-scan-converter.c cairo-clip.c cairo-color.c cairo-composite-rectangles.c \
    cairo-compositor.c cairo-contour.c cairo-damage.c cairo-debug.c cairo-default-context.c \
    cairo-device.c cairo-error.c cairo-fallback-compositor.c cairo-fixed.c \
    cairo-font-face-twin-data.c cairo-font-face-twin.c cairo-font-face.c cairo-font-options.c \
    cairo-freed-pool.c cairo-freelist.c cairo-gstate.c cairo-hash.c cairo-hull.c \
    cairo-image-compositor.c cairo-image-info.c cairo-image-source.c cairo-image-surface.c \
    cairo-line.c cairo-lzw.c cairo-mask-compositor.c cairo-matrix.c cairo-mempool.c \
    cairo-mesh-pattern-rasterizer.c cairo-misc.c cairo-mono-scan-converter.c cairo-mutex.c \
    cairo-no-compositor.c cairo-observer.c cairo-output-stream.c cairo-paginated-surface.c \
    cairo-path-bounds.c cairo-path-fill.c cairo-path-fixed.c cairo-path-in-fill.c \
    cairo-path-stroke-boxes.c cairo-path-stroke-polygon.c cairo-path-stroke-traps.c \
    cairo-path-stroke-tristrip.c cairo-path-stroke.c cairo-path.c cairo-pattern.c cairo-pen.c \
    cairo-polygon-intersect.c cairo-polygon-reduce.c cairo-polygon.c cairo-raster-source-pattern.c \
    cairo-recording-surface.c cairo-rectangle.c cairo-rectangular-scan-converter.c cairo-region.c \
    cairo-rtree.c cairo-scaled-font.c cairo-shape-mask-compositor.c cairo-slope.c \
    cairo-spans-compositor.c cairo-spans.c cairo-spline.c cairo-stroke-dash.c cairo-stroke-style.c \
    cairo-surface-clipper.c cairo-surface-fallback.c cairo-surface-observer.c cairo-surface-offset.c \
    cairo-surface-snapshot.c cairo-surface-subsurface.c cairo-surface-wrapper.c cairo-surface.c \
    cairo-time.c cairo-tor-scan-converter.c cairo-tor22-scan-converter.c cairo-toy-font-face.c \
    cairo-traps-compositor.c cairo-traps.c cairo-tristrip.c cairo-unicode.c cairo-user-font.c \
    cairo-version.c cairo-wideint.c cairo.c cairo-cff-subset.c cairo-scaled-font-subsets.c \
    cairo-truetype-subset.c cairo-type1-fallback.c cairo-type1-glyph-names.c cairo-type1-subset.c \
    cairo-type3-glyph-surface.c cairo-pdf-operators.c cairo-pdf-shading.c cairo-tag-attributes.c \
    cairo-tag-stack.c cairo-deflate-stream.c \
    cairo-png.c \
    cairo-ft-font.c cairo-colr-glyph-render.c cairo-svg-glyph-render.c \
    cairo-script-surface.c \
    cairo-ps-surface.c \
    cairo-pdf-surface.c cairo-pdf-interchange.c \
    cairo-svg-surface.c \
    cairo-tee-surface.c"

  dnl pixman 0.46.4 as pixman/meson.build lists it, plus the SIMD set meson enables (ext-pixman's
  dnl list): SSE2 is x86-64's baseline; AArch64 takes pixman's A64 NEON assembly.
  pixman_lib=" \
    pixman.c pixman-access.c pixman-access-accessors.c pixman-arm.c pixman-bits-image.c \
    pixman-combine32.c pixman-combine-float.c pixman-conical-gradient.c pixman-edge.c \
    pixman-edge-accessors.c pixman-fast-path.c pixman-filter.c pixman-glyph.c pixman-general.c \
    pixman-gradient-walker.c pixman-image.c pixman-implementation.c pixman-linear-gradient.c \
    pixman-matrix.c pixman-mips.c pixman-noop.c pixman-ppc.c pixman-radial-gradient.c \
    pixman-region16.c pixman-region32.c pixman-region64f.c pixman-riscv.c pixman-solid-fill.c \
    pixman-timer.c pixman-trap.c pixman-utils.c pixman-x86.c"
  case $host_cpu in
    x86_64*|amd64*)
      pixman_lib="$pixman_lib pixman-sse2.c"
      ;;
    aarch64*|arm64*)
      pixman_lib="$pixman_lib pixman-arm-neon.c pixman-arma64-neon-asm.S pixman-arma64-neon-asm-bilinear.S"
      ;;
  esac

  dnl cairo's and pixman's own sources: written the way PHP_ADD_SOURCES_X writes a rule, but
  dnl without $(COMMON_FLAGS), so PHP's include paths (and phpize's config.h) never reach them
  dnl and cairo's '#include "config.h"' finds src/cairo-config/config.h. The flags are meson's
  dnl for a non-MSVC build of each library, optimised and quiet.
  case $ext_dir in
    "") cairo_srcdir="$abs_srcdir/"; cairo_bdir="" ;;
    *) cairo_srcdir="$abs_srcdir/$ext_dir/"; cairo_bdir="$ext_dir/" ;;
  esac
  cairo_inc="-I${cairo_srcdir}src/cairo-config -I${cairo_srcdir}src/cairo-include -I${cairo_srcdir}lib/cairo/src -I${cairo_srcdir}lib/pixman/pixman"
  cairo_cc_cairo="$shared_c_pre $cairo_inc $CAIRO_DEPS_CFLAGS \$(CFLAGS_CLEAN) $pic_setting -std=gnu11 -O2 -D_GNU_SOURCE -DCAIRO_COMPILATION -fvisibility=hidden -fno-strict-aliasing -fno-common -pthread -w"
  cairo_cc_pixman="$shared_c_pre $cairo_inc \$(CFLAGS_CLEAN) $pic_setting -std=gnu99 -O2 -DHAVE_CONFIG_H -fvisibility=hidden -fno-strict-aliasing -pthread -w"
  if test "$ext_shared" != "yes"; then
    cairo_cc_cairo="$php_c_pre $cairo_inc $CAIRO_DEPS_CFLAGS \$(CFLAGS_CLEAN) -std=gnu11 -O2 -D_GNU_SOURCE -DCAIRO_COMPILATION -fvisibility=hidden -fno-strict-aliasing -fno-common -pthread -w"
    cairo_cc_pixman="$php_c_pre $cairo_inc \$(CFLAGS_CLEAN) -std=gnu99 -O2 -DHAVE_CONFIG_H -fvisibility=hidden -fno-strict-aliasing -pthread -w"
  fi

  cairo_rule() {
    cairo_obj=$cairo_bdir$(echo "$1" | $SED -e 's/\.[[a-zA-Z]]*$//')
    if test "$ext_shared" = "yes"; then
      shared_objects_cairo="$shared_objects_cairo $cairo_obj.lo"
    else
      PHP_GLOBAL_OBJS="$PHP_GLOBAL_OBJS $cairo_obj.lo"
    fi
    cat >>Makefile.objects<<EOF
-include $cairo_obj.dep
$cairo_obj.lo: $cairo_srcdir$1
	$2 -c $cairo_srcdir$1 -o $cairo_obj.lo -MMD -MF $cairo_obj.dep -MT $cairo_obj.lo
EOF
  }

  PHP_ADD_BUILD_DIR([$ext_builddir/lib/cairo/src])
  for cairo_src in $cairo_lib; do
    cairo_rule "lib/cairo/src/$cairo_src" "$cairo_cc_cairo"
  done
  PHP_ADD_BUILD_DIR([$ext_builddir/lib/pixman/pixman])
  for cairo_src in $pixman_lib; do
    cairo_rule "lib/pixman/pixman/$cairo_src" "$cairo_cc_pixman"
  done

  dnl Export get_module only: cairo and pixman stay local, so a system libcairo or libpixman
  dnl another extension loads (GTK's) can neither take this binding's calls nor be taken by them.
  case $host_os in
    darwin*)
      CAIRO_SHARED_LIBADD="$CAIRO_SHARED_LIBADD -Wl,-exported_symbol,_get_module"
      ;;
    *)
      CAIRO_SHARED_LIBADD="$CAIRO_SHARED_LIBADD -Wl,--version-script=$ext_srcdir/src/cairo.map"
      PHP_ADD_LIBRARY([pthread],, [CAIRO_SHARED_LIBADD])
      PHP_ADD_LIBRARY([m],, [CAIRO_SHARED_LIBADD])
      PHP_ADD_LIBRARY([dl],, [CAIRO_SHARED_LIBADD])
      ;;
  esac
  PHP_SUBST([CAIRO_SHARED_LIBADD])
fi

<div align="center" id="header">

<h1>ext-cairo</h1>

<h3>cairo 1.18.6 bound 1:1 into PHP 8.4+, with cairo and pixman compiled in</h3>


[![CI](https://img.shields.io/github/actions/workflow/status/php-io-extensions/cairo/ci.yml?style=flat-square&label=CI)](https://github.com/php-io-extensions/cairo/actions/workflows/ci.yml)
[![Packagist](https://img.shields.io/packagist/v/php-io-extensions/cairo?style=flat-square)](https://packagist.org/packages/php-io-extensions/cairo)
[![PHP](https://img.shields.io/packagist/dependency-v/php-io-extensions/cairo/php?style=flat-square&label=PHP)](https://packagist.org/packages/php-io-extensions/cairo)
[![License](https://img.shields.io/github/license/php-io-extensions/cairo?style=flat-square)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-linux_%7C_macos-blue?style=flat-square&logo=linux&logoColor=white)](https://www.cairographics.org)
[![PIE](https://img.shields.io/badge/PIE-installable-4f5b93?style=flat-square&logo=php&logoColor=white)](https://github.com/php/pie)

</div>

Drawing vector graphics well takes more than filling shapes. Curves need the right winding rule. Strokes need joins, caps and dashes. Clips nest, groups composite, and gradients and meshes paint through a transform. Text has to come from real fonts. The same drawing should come out identical as pixels, PDF, PostScript or SVG.

<b>cairo</b> is the C library that does all of this, and GTK, Firefox, Inkscape and Poppler draw with it. It gives you one drawing model over many targets: image surfaces backed by pixman, recording surfaces you can replay, and PDF, PostScript, SVG and script output. It brings FreeType and fontconfig fonts, user fonts you draw yourself, and PNG in and out.

<b>The only problem?</b> PHP can't reach it. This extension binds every public function of cairo's core, PDF, PostScript, SVG, script, tee and FreeType headers one to one, under the C names. cairo and pixman are compiled into the module from unchanged copies of the upstream tags, so a system libcairo is never involved. Structs are typed classes. Contexts, surfaces, patterns and fonts are objects holding one cairo reference. Callbacks are PHP callables. No defaults, no composites, no opinions: what cairo documents is what you call.

## Basic usage

```php
<?php
// A blue disc with a dashed white ring, on a 64×64 surface.
$surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 64, 64);
$cr = cairo_create($surface);

cairo_set_source_rgb($cr, 0.1, 0.4, 0.9);
cairo_arc($cr, 32, 32, 24, 0, 2 * M_PI);
cairo_fill($cr);

cairo_set_source_rgba($cr, 1, 1, 1, 0.8);
cairo_set_line_width($cr, 4);
cairo_set_dash($cr, [6, 4], 2, 0);
cairo_arc($cr, 32, 32, 24, 0, 2 * M_PI);
cairo_stroke($cr);

// Pixels are premultiplied ARGB32 in native byte order.
cairo_surface_flush($surface);
$pixels = cairo_image_surface_get_data($surface, true);
printf("%08x\n", unpack('V', $pixels, (32 * 64 + 32) * 4)[1]); // ff1966e6
echo cairo_status_to_string(cairo_surface_write_to_png($surface, 'disc.png')), "\n"; // no error has occurred
```

## Requirements

- PHP 8.4 or newer, NTS or ZTS, with `phpize` and `php-config`.
- A C compiler and `pkg-config`.
- FreeType, fontconfig, libpng and zlib development files. cairo and pixman themselves are compiled in.

```bash
# Debian, Ubuntu, Raspberry Pi OS
sudo apt install build-essential php8.4-dev pkg-config libfreetype-dev libfontconfig-dev libpng-dev zlib1g-dev

# macOS: Xcode Command Line Tools, and Homebrew's PHP ships phpize and php-config
xcode-select --install
brew install pkg-config freetype fontconfig libpng
```

## Installation

### With PHP PIE (recommended)

```bash
pie install php-io-extensions/cairo
```

### Manually (install script)

```bash
git clone https://github.com/php-io-extensions/cairo.git
cd cairo

./install-debian-trixie.sh             # Debian Trixie, Ubuntu 24.04+, Raspberry Pi OS: the php on PATH
./install-macos.sh                     # Homebrew php@8.4 and php@8.4-zts
./install-macos.sh /path/to/bin/php    # either script takes specific PHP binaries
```

### Manually (phpize)

```bash
git clone https://github.com/php-io-extensions/cairo.git
cd cairo
phpize
./configure --enable-cairo
make -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu)"
sudo make install
```

Then add `extension=cairo.so` to your `php.ini`, or to a file in the scan directory `php --ini` reports.

### Verify

```console
$ php --ri cairo

cairo

cairo support => enabled
Version => 0.11.0
cairo version => 1.18.6
cairo commit => 018b3424a10ecd37450360f21454ecf0f3007e17
pixman commit => 9cc163c9da0fb4da430641715313d95a6ec466d9
```

## API

All 394 public functions of `cairo.h`, `cairo-pdf.h`, `cairo-ps.h`, `cairo-svg.h`, `cairo-script.h`, `cairo-tee.h` and `cairo-ft.h`, under their C names, every C parameter its own PHP parameter in C order. The stubs in [`stubs/`](stubs) declare each one, and the comment above a function says how it crosses when that is not obvious from the types.

### Translations

- **Constants:** every enum value (`CAIRO_FORMAT_*`, `CAIRO_OPERATOR_*`, `CAIRO_STATUS_*`, `CAIRO_PDF_VERSION_*`, …), the `#define`s (`CAIRO_MIME_TYPE_*`, `CAIRO_TAG_*`, `CAIRO_VERSION*`, …).
- **Handles** are final classes named after the C type: `cairo_t`, `cairo_surface_t`, `cairo_device_t`, `cairo_pattern_t`, `cairo_font_face_t`, `cairo_scaled_font_t`, `cairo_region_t` and `cairo_font_options_t`. Each holds one cairo reference. The function that made it handed one over, or the binding took one: getters such as `cairo_get_target()` and `cairo_pattern_get_surface()`, and `fromPointer()`. Dropping the object drops the reference. `*_destroy()` drops it at once, and the handle then holds NULL. `pointer()` gives the native address. `fromPointer($address)` makes a handle on an object another extension holds.
- **Structs** are final classes with the C fields as typed properties: `cairo_matrix_t`, `cairo_rectangle_t`, `cairo_rectangle_int_t`, `cairo_glyph_t`, `cairo_text_cluster_t`, `cairo_text_extents_t`, `cairo_font_extents_t`. They are copied in at each call. A struct cairo writes (a matrix being initialized, extents being measured) is written back into the object you passed. `cairo_path_t` and `cairo_rectangle_list_t` also keep the native object cairo made, until `cairo_path_destroy()` or `cairo_rectangle_list_destroy()` or the object goes. `cairo_path_data_t` is the element union, with both a `header` and a `point` view.
- **User-data keys** are `cairo_user_data_key_t` objects. The object is the key, as its address is in C.
- **Out-parameters:** C `double *`, `int *` and the like are PHP references (`cairo_get_current_point($cr, $x, $y)`).
- **Lists:** dashes, glyphs, clusters and region rectangles are PHP lists. The count you pass is the count cairo reads, zero past the end of the list. Glyph, cluster and region-rectangle parameters also take the address of a native array (from `cairo_glyph_allocate()`, or from another extension).
- **Pixels stay in C unless asked for.** `cairo_image_surface_get_data()` returns the address C returns. `cairo_image_surface_get_data($surface, true)` returns a copy as a string. `cairo_image_surface_create_for_data()` takes the address of memory you keep alive while the surface uses it.
- **Callbacks** are PHP callables in place of a C function and closure pair. The closure argument stays, and is passed back to the callable as in C. Stream writers are `fn(mixed $closure, string $data, int $length): int` and return a `cairo_status_t`. Readers fill `$data` by reference. User fonts, raster sources and observers are called with handles that are valid while the callable runs. `*_destroy` callables run when cairo releases what they were given with. Every callable runs on the PHP thread that set it, during a cairo call. A stream, user-font or raster-source callable that throws gives cairo an error (`CAIRO_STATUS_WRITE_ERROR`, `_READ_ERROR` or `_USER_FONT_ERROR`). Any exception surfaces when the cairo call returns.
- **FreeType and fontconfig:** `FT_Face` and `FcPattern *` cross as addresses, such as the `pointer()` of an ext-freetype face or an ext-fontconfig pattern.
- **Filenames** are PHP paths under `open_basedir`. A name outside it gets what cairo returns when it cannot open a file: `null`, or `CAIRO_STATUS_WRITE_ERROR` from `cairo_surface_write_to_png()`. A name with a NUL byte is a `ValueError`.

### Errors

cairo reports failure in its status objects: a nil surface or pattern, a context in an error state, a `cairo_status_t`. Those come back as cairo makes them. The binding refuses a call only when cairo would crash on it. Every refusal throws a `ValueError` before cairo runs:

- A handle that holds NULL, in the functions where cairo dereferences it. The handle holds NULL after `*_destroy()`, after the callback that handed it over returned, or when it came from `fromPointer(0)`. Where cairo checks for NULL itself, NULL passes through.
- An index past the last rectangle in `cairo_region_get_rectangle()`.
- A call cairo `assert()`s on. cairo's default build keeps its assertions, and so does this one, so each would be an `abort()`: content other than `CAIRO_CONTENT_COLOR`, `_ALPHA` or `_COLOR_ALPHA` in `cairo_push_group_with_content()`, a device scale of 0, `cairo_device_release()` with no acquire left to release, and `cairo_ft_scaled_font_unlock_face()` with no lock left on its `FT_Face`.
- A nil font face (one cairo returned for a failed call) in the `cairo_ft_font_face_*_synthesize()` functions.

While a device is acquired, or an `FT_Face` locked, the binding holds a reference on it, because cairo asserts when a locked object is destroyed. An acquire or lock never released keeps its object until the process ends.

## Running the test suite

```bash
composer install
php -d memory_limit=128M vendor/bin/pest
```

The suite needs ext-posi, for the pixel arrays the drawing tests use. It holds cairo's own tests ported from its `test/` directory. 57 drawing tests compare what they draw with cairo's reference images. The suite also covers what the binding adds. `tests/Probes` runs only on a probe build (`./configure --enable-cairo-probes`). It shows that each refusal stands in front of a real crash.

## Security

See [SECURITY.md](SECURITY.md). Fonts and images are trusted input.

## License

MIT for this extension. cairo is LGPL-2.1 or MPL-1.1, at your choice ([lib/cairo/COPYING](lib/cairo/COPYING)). pixman is MIT ([lib/pixman/COPYING](lib/pixman/COPYING)).

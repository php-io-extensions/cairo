# Security Policy

## Supported versions

ext-cairo is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/cairo](https://github.com/php-io-extensions/cairo) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform and CPU, PHP build (NTS or ZTS), and
steps to reproduce (`php --ri cairo` shows the extension version and the cairo and pixman commits
it carries).

A defect in cairo, pixman, FreeType, fontconfig or libpng belongs with that project. Report it
here as well when ext-cairo should guard against it.

## Security model

cairo checks most of its arguments itself and reports failure through status objects. ext-cairo
stands between PHP and cairo where cairo does not:

- **Fonts and images are trusted input.** Font files go to the system FreeType. A PDF, PostScript or
  SVG surface also parses the tables of every font it embeds, in cairo's own subsetters. PNG files
  and streams go to the system libpng. Load only fonts and images you trust.
- **Memory.** Strings cairo keeps (mime data) are copied, and the copy lives as long as cairo holds
  it. Lists are copied for each call, sized from the count you pass and zeroed past the list. Only
  addresses cross without a copy, and the caller vouches for each one:
  `cairo_image_surface_create_for_data()`'s pixels, which must stay alive while the surface uses them;
  native glyph, cluster and rectangle arrays; `FT_Face` and `FcPattern *` addresses; and
  `fromPointer()`.
- **Inputs cairo would crash on.** A handle that holds NULL, in each function where cairo dereferences
  it; an index past the last rectangle in `cairo_region_get_rectangle()`; a nil font face in the FT
  synthesize functions; and the calls cairo `assert()`s on (cairo's default build, and this one, keep
  assertions): invalid group content, a device scale of 0, and a device release or FT face unlock
  with nothing held. Each is a `ValueError` before cairo runs. While a device is acquired or an
  `FT_Face` locked, the binding holds a reference on it, so a locked object is never destroyed. `tools/sweep.php --null` calls every function with NULL for each handle and
  `?string` parameter, in separate processes, to find them. `tools/sweep.php` calls every function
  with zero, negative, huge, infinite and NaN arguments and released handles. A test in
  `tests/Probes` shows the crash behind each refusal on a probe build.
- **Files.** The six functions that open a file by name check it against `open_basedir`, and refuse
  a name with a NUL byte.
- **Symbols.** The module exports `get_module` only, so a system libcairo or libpixman another
  extension loads never takes over the binding's calls.
- **Callbacks and threads.** cairo may release an object on any thread. The PHP values the binding
  gives cairo (callables, user data, closures) are called and released only on the PHP thread that
  set them. A value released on another thread is handed back to that thread. At request end, every
  value cairo still holds is released and its record marked dead, so a later release touches no PHP
  memory. Handles a callback receives hold NULL once it returns.

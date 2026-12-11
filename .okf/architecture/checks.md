---
type: Architecture
title: Safety checks
description: What ext-cairo refuses before cairo 1.18.6 runs, and how PHP values cairo holds are kept safe.
resource: src/runtime.c
tags: [cairo, security]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-11T03:14:58Z }
---

# Safety checks

- `cairo-null-handle`: a handle holding NULL is refused (`phpcairo_live`) only where `tools/sweep.php --null` showed cairo dereferencing it. The parameters in `tools/nullpass.txt` are checked by cairo and pass NULL through (`phpcairo_ptr`, or the hand-written function hands NULL on). Probe: `tests/Probes/NullHandleTest.php` (SIGSEGV, macOS and Linux).
- `cairo-region-nth`: `cairo_region_get_rectangle()` indexes pixman's boxes unchecked (`cairo-region.c:476`); an index outside 0..n-1 is refused unless the region is in error. Probe: `tests/Probes/RegionNthTest.php` (libgmalloc guard page, macOS only).
- Assertions (cairo's default build keeps them; an `abort()` is process death), probes in `tests/Probes/AssertTest.php` (SIGABRT, macOS and Linux): `cairo-group-content` (content outside the three values reaches `_cairo_format_from_content`'s assert, unless the context is in error), `cairo-device-scale` (a scale of 0 fails `cairo_matrix_invert` before an assert, unless the surface is in error or finished), `cairo-device-release` (no acquire held: `mutex_depth > 0` assert), `cairo-ft-unlock` (no lock held on the FT_Face: `lock_count > 0` assert; a lock and unlock in a row finds the FT_Face).
- `cairo-font-face-nil`: the synthesize functions read a nil face's NULL backend (SIGSEGV); a nil face is the one whose reference count is 0. Probe in `AssertTest.php`.
- Held locks (`phpcairo_held_*`, `src/runtime.c`): device acquires and FT_Face locks counted per key, process-wide, under the record lock; one reference on the device, or on the scaled font of the first lock, while the count is above 0, since cairo asserts when a locked device or unscaled font is destroyed.
- Strings: `?string` unless `tools/nullstringcrash.txt` lists the parameter (10 that cairo dereferences when NULL).
- Filenames (`write_to_png`, `create_from_png`, pdf/ps/svg `surface_create`, `script_create`): `Z_PARAM_PATH_STR` and `php_check_open_basedir`; refused, NULL or `CAIRO_STATUS_WRITE_ERROR`.
- Records (`phpcairo_rec`, `src/runtime.h`): callables, user data, closures and mime bytes cairo holds. Values are called and released only on the owner PHP thread; frees on other threads are handed back; request end marks every live record dead.
- Not refusals: list elements of the wrong class (`list_struct`, a TypeError while marshalling), and the binding's own copies running out of memory.
- Only `get_module` is exported (`src/cairo.map` on Linux).

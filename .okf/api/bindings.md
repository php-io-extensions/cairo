---
type: API
title: Bindings
description: What ext-cairo binds, under which names, and how values cross.
resource: stubs/cairo_types.stub.php
tags: [cairo, api]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-11T03:14:58Z }
---

# Bindings

- All 394 public functions of `cairo.h`, `cairo-pdf.h`, `cairo-ps.h`, `cairo-svg.h`, `cairo-script.h`, `cairo-tee.h` and `cairo-ft.h` (the system's, `pkg-config --variable=includedir cairo`), C names, C parameter order. 102 are hand-written (`tools/hand/`), 292 written out by `tools/generate.php`.
- Handles (one cairo reference each, `pointer()`, `fromPointer()`): `cairo_t`, `cairo_surface_t`, `cairo_device_t`, `cairo_pattern_t`, `cairo_font_face_t`, `cairo_scaled_font_t`, `cairo_region_t`, `cairo_font_options_t` (owns its options when `_create()` or `_copy()` made it). Getters take a reference of their own; `*_destroy()` leaves the handle holding NULL.
- Structs copied in and out: `cairo_matrix_t`, `cairo_rectangle_t`, `cairo_rectangle_int_t`, `cairo_glyph_t`, `cairo_text_cluster_t`, `cairo_text_extents_t`, `cairo_font_extents_t`. `cairo_path_t` and `cairo_rectangle_list_t` also keep cairo's native object until their `*_destroy()`. `cairo_path_data_t` carries both union views. `cairo_user_data_key_t`: the object is the key.
- Constants: every enum value and `#define` of the seven headers, `@cvalue`.
- Lists (dashes, glyphs, clusters, region rectangles) are read for the count passed, zero past the list; glyph, cluster and rectangle parameters also take a native address.
- `cairo_image_surface_get_data($surface, bool $copy = false)`: the address by default, a string copy with `$copy`. `cairo_image_surface_create_for_data()` takes an address the caller keeps alive.
- Callbacks: PHP callables in place of the function pointer; the closure argument stays. Streams return a `cairo_status_t`; a throwing stream, user-font or raster-source callable gives cairo its write, read or user-font error.
- `FT_Face` and `FcPattern *` cross as addresses.
- `cairo_device_acquire()` and `cairo_ft_scaled_font_lock_face()` make the binding hold a reference on the device or scaled font until the matching release or unlock.
- The six filename functions take PHP paths under `open_basedir`.
- Every translation is in the README's "Translations"; there are no others.

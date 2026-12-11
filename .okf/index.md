---
okf_version: "0.2"
---

# ext-cairo

1:1 PHP bindings of cairo 1.18.6 with pixman 0.46.4 (both vendored, unchanged), a C 2D vector graphics library with image, recording, PDF, PostScript, SVG and script surfaces. Version 0.11.0. Linux, macOS. PHP 8.4 NTS + ZTS.

# API

* [Bindings](api/bindings.md) — 394 functions over seven headers, handle and struct classes, constants, how callbacks and addresses cross.

# Architecture

* [Safety checks](architecture/checks.md) — the two kept refusals, open_basedir, records and threads, symbol export.

# Runbooks

* [Build, generate, test](runbooks/build.md) — Mac NTS/ZTS, Debian, the generator, the NULL and five-set sweeps, probe builds.

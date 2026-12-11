---
type: Runbook
title: Build, generate, test
description: Building ext-cairo on macOS and Debian, regenerating the sources, running Pest, the probes and the sweeps.
resource: install-macos.sh
tags: [cairo, build]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-11T02:12:33Z }
---

# Build, generate, test

1. macOS: `./install-macos.sh` builds in a temp copy for Homebrew `php@8.4` and `php@8.4-zts`, signs ad hoc, writes `30-cairo.ini`. Needs `brew install pkg-config freetype fontconfig libpng`.
2. Debian/Pi: `./install-debian-trixie.sh` (needs `php8.4-dev`, `pkg-config`, `libfreetype-dev`, `libfontconfig-dev`, `libpng-dev`, `zlib1g-dev`).
3. Probe build: `CAIRO_CONFIGURE=--enable-cairo-probes` with either script, or `./configure --enable-cairo --enable-cairo-probes`. Never ship one.
4. Sources: `php tools/generate.php lib/cairo/src <scratch dir> .` rewrites `src/<group>.c` and `stubs/cairo_<group>.stub.php`; then `php /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`. Commit stubs, sources and arginfo together.
5. Pest on both builds: `php -d memory_limit=128M vendor/bin/pest`, with ext-posi loaded (test-only). `tests/Probes` skips unless `PHPCAIRO_PROBES` is defined.
6. Sweeps (probe build for `--null`): `php tools/sweep.php --null [<name>]` after adding or changing a function with a handle or `?string` parameter; `php tools/sweep.php` after changing a shared check; `php tools/sweep.php --one <name>:<0..4>` for each other changed function. A signal, nonzero exit or hang is a failure.

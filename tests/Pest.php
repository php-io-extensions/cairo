<?php

declare(strict_types=1);

if (! extension_loaded('cairo')) {
    throw new RuntimeException('The cairo extension is not loaded; run ./install-macos.sh or ./install-debian-trixie.sh');
}

/** The $count bytes at $address: copied into memory ext-posi holds, read there, and that memory freed. */
function ct_bytes_at(int $address, int $count): string
{
    $copy = posi_mem_alloc($count);
    memcpy($copy, $address, $count);
    $bytes = posi_mem_read($copy, $count);
    posi_mem_free($copy);

    return $bytes;
}

/** A new scratch directory for the files a test writes; it and its files are removed when PHP exits. */
function ct_scratch(): string
{
    $dir = sys_get_temp_dir().'/ext-cairo-'.getmypid().'-'.bin2hex(random_bytes(4));
    mkdir($dir);
    register_shutdown_function(static function () use ($dir): void {
        array_map('unlink', glob($dir.'/*') ?: []);
        rmdir($dir);
    });

    return $dir;
}

/** A context on a new image surface of the size; the context holds the surface's only reference. */
function ct_context(int $width, int $height, int $format = CAIRO_FORMAT_ARGB32): cairo_t
{
    $surface = cairo_image_surface_create($format, $width, $height);
    $cr = cairo_create($surface);
    cairo_surface_destroy($surface);

    return $cr;
}

/** The addresses ct_data_surface() allocated for the drawing ct_render() runs; freed when it ends. */
$GLOBALS['ct_data'] = [];

/**
 * An image surface on a copy of $bytes in memory ext-posi holds, as cairo's tests make one on a C array.
 * The memory is freed when the ct_render() drawing ends, so the drawing finishes the surface first, as they do.
 */
function ct_data_surface(string $bytes, int $format, int $width, int $height, int $stride): cairo_surface_t
{
    $address = posi_mem_alloc(strlen($bytes));
    posi_mem_write($address, $bytes);
    $GLOBALS['ct_data'][] = $address;

    return cairo_image_surface_create_for_data($address, $format, $width, $height, $stride);
}

/** cairo-test.c's cairo_test_paint_checkered(): a 12x12 light and dark gray check, repeated, unfiltered. */
function ct_paint_checkered(cairo_t $cr): void
{
    $check = cairo_image_surface_create(CAIRO_FORMAT_RGB24, 12, 12);
    $c = cairo_create($check);
    cairo_set_source_rgb($c, 0.75, 0.75, 0.75);
    cairo_paint($c);
    cairo_set_source_rgb($c, 0.25, 0.25, 0.25);
    cairo_rectangle($c, 6, 0, 6, 6);
    cairo_rectangle($c, 0, 6, 6, 6);
    cairo_fill($c);
    cairo_destroy($c);

    cairo_save($cr);
    cairo_set_source_surface($cr, $check, 0, 0);
    cairo_surface_destroy($check);
    cairo_pattern_set_filter(cairo_get_source($cr), CAIRO_FILTER_NEAREST);
    cairo_pattern_set_extend(cairo_get_source($cr), CAIRO_EXTEND_REPEAT);
    cairo_paint($cr);
    cairo_restore($cr);
}

/**
 * Runs a drawing as cairo-test.c runs it on the image target, ARGB32: a context on a new surface, cleared,
 * the "@cairo: Sans" toy face selected, the font options set, and the drawing between save and restore.
 */
function ct_render(int $width, int $height, callable $draw): cairo_surface_t
{
    $surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, $width, $height);
    $cr = cairo_create($surface);

    cairo_save($cr);
    cairo_set_operator($cr, CAIRO_OPERATOR_CLEAR);
    cairo_paint($cr);
    cairo_restore($cr);

    cairo_select_font_face($cr, '@cairo: Sans', CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    $options = cairo_font_options_create();
    cairo_font_options_set_hint_style($options, CAIRO_HINT_STYLE_NONE);
    cairo_font_options_set_hint_metrics($options, CAIRO_HINT_METRICS_ON);
    cairo_font_options_set_antialias($options, CAIRO_ANTIALIAS_GRAY);
    cairo_set_font_options($cr, $options);
    cairo_font_options_destroy($options);

    cairo_save($cr);
    $draw($cr, $width, $height);
    cairo_restore($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_destroy($cr);
    cairo_surface_flush($surface);

    foreach ($GLOBALS['ct_data'] as $address) {
        posi_mem_free($address);
    }
    $GLOBALS['ct_data'] = [];

    return $surface;
}

/**
 * The reference image cairo-test.c picks for the image target, ARGB32: <name>.image.argb32.ref.png,
 * <name>.image.ref.png, <name>.argb32.ref.png, then <name>.ref.png, from tests/reference.
 */
function ct_reference(string $name): string
{
    foreach (['.image.argb32', '.image', '.argb32', ''] as $infix) {
        $file = __DIR__."/reference/$name$infix.ref.png";
        if (is_file($file)) {
            return $file;
        }
    }
    throw new RuntimeException("No reference image for $name");
}

/**
 * A PNG in one form for comparing: read by cairo, painted with SOURCE onto an ARGB32 surface, written again.
 * Two images give the same string exactly when their pixels match after the PNG round trip cairo-test.c compares.
 */
function ct_normalized(string $png): string
{
    $offset = 0;
    $image = cairo_image_surface_create_from_png_stream(static function (mixed $closure, mixed &$data, int $length) use ($png, &$offset): int {
        if (strlen($png) - $offset < $length) {
            return CAIRO_STATUS_READ_ERROR;
        }
        $data = substr($png, $offset, $length);
        $offset += $length;

        return CAIRO_STATUS_SUCCESS;
    }, null);
    expect(cairo_surface_status($image))->toBe(CAIRO_STATUS_SUCCESS);

    $argb = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, cairo_image_surface_get_width($image), cairo_image_surface_get_height($image));
    $cr = cairo_create($argb);
    cairo_set_operator($cr, CAIRO_OPERATOR_SOURCE);
    cairo_set_source_surface($cr, $image, 0, 0);
    cairo_paint($cr);
    cairo_destroy($cr);
    cairo_surface_destroy($image);

    $out = ct_png($argb);
    cairo_surface_destroy($argb);

    return $out;
}

/** The PNG cairo writes for a surface, as a string. */
function ct_png(cairo_surface_t $surface): string
{
    $png = '';
    $status = cairo_surface_write_to_png_stream($surface, static function (mixed $closure, string $data, int $length) use (&$png): int {
        $png .= $data;

        return CAIRO_STATUS_SUCCESS;
    }, null);
    expect($status)->toBe(CAIRO_STATUS_SUCCESS);

    return $png;
}

const CT_SIGBUS = PHP_OS_FAMILY === 'Darwin' ? 10 : 7;
const CT_SIGSEGV = 11;

/**
 * Skips a tests/Probes test unless the loaded ext-cairo is a probe build (--enable-cairo-probes), the only build
 * where env PHPCAIRO_PROBE_OFF turns a kept refusal off.
 */
function ct_require_probe_build(): void
{
    if (! defined('PHPCAIRO_PROBES')) {
        test()->markTestSkipped('ext-cairo is not a probe build (configure --enable-cairo-probes): PHPCAIRO_PROBES is undefined');
    }
}

/** Skips a probe whose over-read faults at a libgmalloc guard page, which only macOS has. */
function ct_require_guard_pages(): void
{
    if (PHP_OS_FAMILY !== 'Darwin') {
        test()->markTestSkipped('the probe faults its over-read at a libgmalloc guard page, which only macOS has');
    }
}

/**
 * Runs $code, a function body, in a child of this PHP with the same ini configuration. What it returns comes back
 * as 'result' (JSON), a throw as 'threw' ("Class: message"), a fatal signal as 'signal'. $siteOff names the kept
 * site env PHPCAIRO_PROBE_OFF turns off (a probe build only). On macOS the child runs under libgmalloc with Zend's
 * allocator off, so a read past a native array faults at a guard page.
 *
 * @return array{signal: ?int, exit: ?int, result: mixed, threw: ?string, survived: bool, stdout: string, stderr: string}
 */
function ct_child(string $code, ?string $siteOff = null): array
{
    $script = <<<PHP
    <?php
    declare(strict_types=1);
    try {
        \$result = (static function () {
    {$code}
        })();
        echo "\\nRESULT ", json_encode(\$result, JSON_PRESERVE_ZERO_FRACTION | JSON_PARTIAL_OUTPUT_ON_ERROR), "\\n";
    } catch (Throwable \$t) {
        echo "\\nREFUSED ", get_class(\$t), ': ', \$t->getMessage(), "\\n";
    }
    echo "SURVIVED\\n";
    PHP;

    $base = tempnam(sys_get_temp_dir(), 'cairo-child');
    $file = $base.'.php';
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPCAIRO_PROBE_OFF'], $env['DYLD_INSERT_LIBRARIES'], $env['USE_ZEND_ALLOC']);
    $env['XDEBUG_MODE'] = 'off';
    if (! is_null($siteOff)) {
        $env['PHPCAIRO_PROBE_OFF'] = $siteOff;
    }
    if (PHP_OS_FAMILY === 'Darwin') {
        $env['DYLD_INSERT_LIBRARIES'] = '/usr/lib/libgmalloc.dylib';
        $env['USE_ZEND_ALLOC'] = '0';
    }

    // No -n: the child reads the same ini files and PHP_INI_SCAN_DIR as this PHP, so it loads the same modules.
    $process = proc_open([PHP_BINARY, '-d', 'memory_limit=128M', $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    $stderr = (string) stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    $status = proc_get_status($process);
    while ($status['running']) {
        usleep(10_000);
        $status = proc_get_status($process);
    }
    proc_close($process);
    @unlink($base);
    @unlink($file);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'exit' => $status['signaled'] ? null : $status['exitcode'],
        'result' => preg_match('/^RESULT (.*)$/m', $stdout, $m) === 1 ? json_decode($m[1], true) : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "SURVIVED\n"),
        'stdout' => $stdout,
        'stderr' => $stderr,
    ];
}

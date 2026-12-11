<?php

declare(strict_types=1);

/*
 * Crash sweep of ext-cairo, each call in its own child process (on macOS under libgmalloc, with Zend's
 * allocator off, so a read past a native array faults at a guard page).
 *
 *   php tools/sweep.php --null [<name>]       every handle and ?string parameter of every function (or of
 *                                             <name>), NULL with the others valid and the cairo-null-handle check
 *                                             off: "<name>:<param> crashes (signal N)" or "<name>:<param> passes
 *                                             NULL". The ones that pass are the parameters cairo checks itself.
 *   php tools/sweep.php                       every function, five argument sets built from its signature.
 *   php tools/sweep.php --one <name>:<0..4>   one function, one argument set.
 *
 * A PHP exception is a pass; a signal or a hang is a failure. Run all of it after a change to a shared check
 * (src/runtime.c, or another check many functions go through); after any other change, each function changed
 * or added, all five sets. Needs a probe build (configure --enable-cairo-probes) for --null.
 *
 * Skipped by the five-set sweep: the functions that take a native address the caller vouches for
 * (cairo_glyph_free, cairo_text_cluster_free, cairo_image_surface_create_for_data, the three cairo-ft.h
 * functions taking an FT_Face or FcPattern *) and cairo_debug_reset_static_data, whose own rule is that no cairo
 * object is left. Lists given as array|int get lists. Children run in a scratch directory: the
 * file-writing functions get junk names.
 */

const SKIP = [
    'cairo_glyph_free', 'cairo_text_cluster_free', 'cairo_image_surface_create_for_data',
    'cairo_ft_font_face_create_for_ft_face', 'cairo_ft_font_face_create_for_pattern', 'cairo_ft_font_options_substitute',
    'cairo_debug_reset_static_data',
];

/** The handle class of a parameter, or null: the classes whose fromPointer(0) holds NULL. */
function sweep_handle_class(ReflectionParameter $p): ?string
{
    $t = $p->getType();
    if (! $t instanceof ReflectionNamedType || ! class_exists($t->getName())) {
        return null;
    }

    return method_exists($t->getName(), 'fromPointer') ? $t->getName() : null;
}

function sweep_writer(): Closure
{
    return static fn (mixed $closure, string $data, int $length): int => CAIRO_STATUS_SUCCESS;
}

function sweep_surface(int $v): cairo_surface_t
{
    return match ($v) {
        1 => cairo_recording_surface_create(CAIRO_CONTENT_COLOR_ALPHA, null),
        2 => cairo_pdf_surface_create_for_stream(sweep_writer(), null, 30, 30),
        3 => (static function () { $s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 4, 4); cairo_surface_destroy($s); return $s; })(),
        4 => cairo_image_surface_create(CAIRO_FORMAT_A8, 300, 7),
        default => cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 16, 16),
    };
}

function sweep_context(int $v): cairo_t
{
    $cr = cairo_create(cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 16, 16));
    match ($v) {
        1 => cairo_rectangle($cr, -1e9, -1e9, 2e9, 2e9),
        2 => (static function () use ($cr) { cairo_set_dash($cr, [0.5, 0.5], 2, 0); cairo_arc($cr, 8, 8, 6, 0, 7); cairo_text_path($cr, 'Ab'); })(),
        3 => cairo_destroy($cr),
        4 => (static function () use ($cr) { cairo_scale($cr, 0, 0); cairo_move_to($cr, NAN, INF); cairo_line_to($cr, 1, 1); })(),
        default => null,
    };

    return $cr;
}

function sweep_pattern(int $v): cairo_pattern_t
{
    return match ($v) {
        1 => (static function () { $p = cairo_pattern_create_linear(0, 0, 1, 1); cairo_pattern_add_color_stop_rgb($p, 0, 1, 0, 0); return $p; })(),
        2 => (static function () { $p = cairo_pattern_create_mesh(); cairo_mesh_pattern_begin_patch($p); cairo_mesh_pattern_move_to($p, 0, 0); cairo_mesh_pattern_line_to($p, 9, 0); cairo_mesh_pattern_line_to($p, 9, 9); cairo_mesh_pattern_end_patch($p); return $p; })(),
        3 => (static function () { $p = cairo_pattern_create_rgb(0, 0, 0); cairo_pattern_destroy($p); return $p; })(),
        4 => cairo_pattern_create_raster_source(null, CAIRO_CONTENT_COLOR_ALPHA, 4, 4),
        default => cairo_pattern_create_rgb(1, 0, 0),
    };
}

function sweep_device(int $v): cairo_device_t
{
    $d = cairo_script_create_for_stream(sweep_writer(), null);
    if ($v === 3) {
        cairo_device_destroy($d);
    }

    return $d;
}

function sweep_font_face(int $v): cairo_font_face_t
{
    return match ($v) {
        1 => cairo_user_font_face_create(),
        2 => cairo_toy_font_face_create("\xff", 7, -1),
        3 => (static function () { $f = cairo_toy_font_face_create('serif', 0, 0); cairo_font_face_destroy($f); return $f; })(),
        4 => cairo_toy_font_face_create('', 1, 1),
        default => cairo_toy_font_face_create('sans', 0, 0),
    };
}

function sweep_region(int $v): cairo_region_t
{
    return match ($v) {
        1 => cairo_region_create_rectangle(new cairo_rectangle_int_t(0, 0, 4, 4)),
        2 => cairo_region_create_rectangles([new cairo_rectangle_int_t(0, 0, 2, 2), new cairo_rectangle_int_t(5, 5, 2, 2)], 2),
        3 => (static function () { $r = cairo_region_create(); cairo_region_destroy($r); return $r; })(),
        4 => cairo_region_create_rectangle(new cairo_rectangle_int_t(-5, -5, -1, 1 << 20)),
        default => cairo_region_create(),
    };
}

function sweep_options(int $v): cairo_font_options_t
{
    $o = $v === 1 ? cairo_font_options_copy(cairo_font_options_create()) : cairo_font_options_create();
    if ($v === 3) {
        cairo_font_options_destroy($o);
    }

    return $o;
}

function sweep_path(int $v): cairo_path_t
{
    return match ($v) {
        1 => new cairo_path_t(),
        2 => new cairo_path_t(0, [new cairo_path_data_t(['type' => CAIRO_PATH_CURVE_TO, 'length' => 4])], 1),
        3 => (static function () { $p = cairo_copy_path(sweep_context(0)); cairo_path_destroy($p); return $p; })(),
        4 => new cairo_path_t(0, [], 5),
        default => cairo_copy_path(sweep_context(2)),
    };
}

function sweep_struct(string $class, int $v): object
{
    $o = new $class();
    if ($v === 0) {
        return $o;
    }
    foreach ((new ReflectionClass($o))->getProperties() as $prop) {
        $t = $prop->getType()?->getName();
        if ($t === 'int') {
            $prop->setValue($o, [0, -1, 1 << 20, 0x7fffffff, 3][$v]);
        } elseif ($t === 'float') {
            $prop->setValue($o, [0.0, -1.0, 1e9, INF, NAN][$v]);
        }
    }

    return $o;
}

function sweep_value(ReflectionParameter $p, int $v): mixed
{
    $type = $p->getType();
    $names = $type instanceof ReflectionUnionType ? array_map(fn ($t) => $t->getName(), $type->getTypes()) : [$type instanceof ReflectionNamedType ? $type->getName() : 'mixed'];
    $name = in_array('array', $names, true) ? 'array' : $names[0];
    if ($name === 'array') {
        $class = match (true) {
            str_contains($p->getName(), 'glyph') => 'cairo_glyph_t',
            str_contains($p->getName(), 'cluster') => 'cairo_text_cluster_t',
            str_contains($p->getName(), 'rect') => 'cairo_rectangle_int_t',
            default => '',
        };
        if ($class === '') {
            return [[], [0.0], [1.0, 2.0, 3.0], array_fill(0, 9, 65536.0), [0.5, -1.0]][$v];
        }

        return [[], [new $class()], [new $class(), sweep_struct($class, 2), new $class()], array_fill(0, 9, sweep_struct($class, 1)), [sweep_struct($class, 3), sweep_struct($class, 4)]][$v];
    }

    return match ($name) {
        'int' => [0, -1, 1 << 20, PHP_INT_MAX, 7][$v],
        'float' => [0.0, -1.0, 1e9, INF, NAN][$v],
        'bool' => $v % 2 === 1,
        'string' => ['abcd', "\xff", str_repeat("\x01", 64), str_repeat("\0", 4096), ''][$v],
        'callable' => static fn (mixed ...$a): int => 0,
        'mixed' => null,
        'cairo_t' => sweep_context($v),
        'cairo_surface_t' => sweep_surface($v),
        'cairo_device_t' => sweep_device($v),
        'cairo_pattern_t' => sweep_pattern($v),
        'cairo_font_face_t' => sweep_font_face($v),
        'cairo_scaled_font_t' => cairo_get_scaled_font(sweep_context($v === 3 ? 0 : $v)),
        'cairo_region_t' => sweep_region($v),
        'cairo_font_options_t' => sweep_options($v),
        'cairo_path_t' => sweep_path($v),
        'cairo_rectangle_list_t' => cairo_copy_clip_rectangle_list(sweep_context($v === 3 ? 0 : $v)),
        default => class_exists($name) ? sweep_struct($name, $v) : null,
    };
}

/** Whether the NULL sweep sets the parameter to NULL: a handle (fromPointer(0)) or a ?string (null). */
function sweep_nullable(ReflectionParameter $p): bool
{
    $t = $p->getType();

    return is_string(sweep_handle_class($p)) || ($t instanceof ReflectionNamedType && $t->getName() === 'string' && $t->allowsNull());
}

/** The arguments of one call: set $variant, or (NULL sweep) parameter $nullAt NULL and the rest valid. */
function sweep_args(ReflectionFunction $f, int $variant, int $nullAt): array
{
    $args = [];
    foreach ($f->getParameters() as $i => $p) {
        $class = sweep_handle_class($p);
        if ($nullAt >= 0 && $i === $nullAt) {
            $args[] = is_string($class) ? $class::fromPointer(0) : null;
        } elseif ($nullAt >= 0) {
            $args[] = $p->isPassedByReference() ? null : sweep_value($p, 0);
        } elseif ($p->isPassedByReference()) {
            $args[] = null;
        } else {
            $args[] = sweep_value($p, $variant);
        }
    }

    return $args;
}

if ($argc > 2 && in_array($argv[1], ['--one', '--null-one'], true)) {
    [$name, $n] = explode(':', $argv[2]);
    $f = new ReflectionFunction($name);
    $args = $argv[1] === '--one' ? sweep_args($f, (int) $n, -1) : sweep_args($f, 0, (int) $n);
    try {
        $f->invokeArgs($args);
        echo "RETURNED\n";
    } catch (Throwable $t) {
        echo 'THREW ', get_class($t), ': ', $t->getMessage(), "\n";
    }
    exit(0);
}

/** @return array{int, int, bool, string} signal (0: none), exit code (-1: signaled), hung, output */
function sweep_child(array $args, string $cwd, string $siteOff): array
{
    $env = getenv();
    unset($env['PHPCAIRO_PROBE_OFF']);
    $env['XDEBUG_MODE'] = 'off';
    if ($siteOff !== '') {
        $env['PHPCAIRO_PROBE_OFF'] = $siteOff;
    }
    if (PHP_OS_FAMILY === 'Darwin') {
        $env['DYLD_INSERT_LIBRARIES'] = '/usr/lib/libgmalloc.dylib';
        $env['USE_ZEND_ALLOC'] = '0';
    }
    $p = proc_open([PHP_BINARY, '-d', 'memory_limit=256M', __FILE__, ...$args], [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, $cwd, $env);
    stream_set_blocking($pipes[1], false);
    stream_set_blocking($pipes[2], false);
    $out = '';
    $start = microtime(true);
    while (($s = proc_get_status($p))['running'] && microtime(true) - $start < 20) {
        $out .= stream_get_contents($pipes[1]).stream_get_contents($pipes[2]);
        usleep(2000);
    }
    $hung = $s['running'];
    if ($hung) {
        proc_terminate($p, 9);
    }
    $out .= stream_get_contents($pipes[1]).stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    proc_close($p);

    return [$s['signaled'] ? $s['termsig'] : 0, $s['signaled'] ? -1 : $s['exitcode'], $hung, $out];
}

$cwd = sys_get_temp_dir().'/cairo-sweep-'.getmypid();
@mkdir($cwd);
$functions = get_extension_funcs('cairo');
sort($functions);
$fails = [];

if (($argv[1] ?? '') === '--null') {
    if (! defined('PHPCAIRO_PROBES')) {
        fwrite(STDERR, "ext-cairo is not a probe build (configure --enable-cairo-probes)\n");
        exit(1);
    }
    $only = $argv[2] ?? '';
    foreach ($functions as $fn) {
        if ($only !== '' && $fn !== $only) {
            continue;
        }
        foreach ((new ReflectionFunction($fn))->getParameters() as $i => $p) {
            if (! sweep_nullable($p)) {
                continue;
            }
            [$signal, $exit, $hung, $out] = sweep_child(['--null-one', "$fn:$i"], $cwd, 'cairo-null-handle');
            $where = "$fn:".$p->getName();
            echo match (true) {
                $signal > 0 => "$where crashes (signal $signal)",
                $hung => "$where hangs",
                str_contains($out, 'RETURNED') || str_contains($out, 'THREW') => "$where passes NULL",
                default => "$where other: ".trim($out),
            }, "\n";
        }
    }
} else {
    $calls = 0;
    foreach ($functions as $fn) {
        if (in_array($fn, SKIP, true)) {
            continue;
        }
        for ($variant = 0; $variant < 5; $variant++) {
            $calls++;
            [$signal, $exit, $hung, $out] = sweep_child(['--one', "$fn:$variant"], $cwd, '');
            if ($hung) {
                $fails[] = "$fn:$variant hang";
            } elseif ($signal > 0 || $exit !== 0) {
                $fails[] = "$fn:$variant ".($signal > 0 ? "signal $signal" : "exit $exit: ".trim(substr($out, -300)));
            }
        }
    }
    echo $calls, ' calls, ', count($fails), " failures\n", implode("\n", $fails), "\n";
}

array_map('unlink', glob($cwd.'/{,.}*[!.]*', GLOB_BRACE) ?: []);
@rmdir($cwd);
exit($fails === [] ? 0 : 1);

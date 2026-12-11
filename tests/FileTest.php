<?php

declare(strict_types=1);

// What the binding adds to the six functions that open a file by name: the name is a PHP path, and PHP's
// open_basedir applies to it. A refused name gets what cairo returns when it cannot open the file: a NULL handle,
// or CAIRO_STATUS_WRITE_ERROR from cairo_surface_write_to_png().

it('opens files inside open_basedir and refuses every file outside it', function (): void {
    $inside = ct_scratch();
    $outside = ct_scratch();

    $child = <<<'PHP'
        [$_, $in, $out] = $argv;
        $warnings = 0;
        set_error_handler(static function (int $level, string $message) use (&$warnings): bool {
            $warnings += str_contains($message, 'open_basedir restriction in effect') ? 1 : 0;

            return true;
        });

        $image = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
        $made = static function (?object $surface): int {
            $status = cairo_surface_status($surface);
            cairo_surface_finish($surface);

            return $status;
        };
        $device = cairo_script_create("$in/a.cs");
        $deviceStatus = cairo_device_status($device);
        cairo_device_finish($device);

        echo json_encode([
            'inside' => [
                cairo_surface_write_to_png($image, "$in/a.png"),
                cairo_surface_status(cairo_image_surface_create_from_png("$in/a.png")),
                $made(cairo_pdf_surface_create("$in/a.pdf", 10, 10)),
                $made(cairo_ps_surface_create("$in/a.ps", 10, 10)),
                $made(cairo_svg_surface_create("$in/a.svg", 10, 10)),
                $deviceStatus,
            ],
            'outside' => [
                cairo_surface_write_to_png($image, "$out/a.png"),
                cairo_image_surface_create_from_png("$out/a.png"),
                cairo_pdf_surface_create("$out/a.pdf", 10, 10),
                cairo_ps_surface_create("$out/a.ps", 10, 10),
                cairo_svg_surface_create("$out/a.svg", 10, 10),
                cairo_script_create("$out/a.cs"),
            ],
            'warnings' => $warnings,
            'unnamed' => cairo_surface_status(cairo_pdf_surface_create(null, 10, 10)),
        ]);
        PHP;

    $process = proc_open(
        [PHP_BINARY, '-d', "open_basedir=$inside", '-r', $child, '--', $inside, $outside],
        [1 => ['pipe', 'w'], 2 => ['pipe', 'w']],
        $pipes,
    );
    $out = stream_get_contents($pipes[1]);
    $err = stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    expect(proc_close($process))->toBe(0, $err);

    $result = json_decode($out, true, flags: JSON_THROW_ON_ERROR);
    expect($result['inside'])->toBe(array_fill(0, 6, CAIRO_STATUS_SUCCESS))
        ->and($result['outside'])->toBe([CAIRO_STATUS_WRITE_ERROR, null, null, null, null, null])
        ->and($result['warnings'])->toBe(6)
        ->and($result['unnamed'])->toBe(CAIRO_STATUS_SUCCESS)
        ->and(glob("$outside/*"))->toBe([])
        ->and(array_map('basename', glob("$inside/*")))->toEqualCanonicalizing(['a.png', 'a.pdf', 'a.ps', 'a.svg', 'a.cs']);
});

it('refuses a filename with a NUL byte in it', function (string $function, Closure $call): void {
    $dir = ct_scratch();

    expect(fn () => $call("$dir/a\0.b"))->toThrow(ValueError::class, "$function(): Argument #")
        ->and(fn () => $call("$dir/a\0.b"))->toThrow(ValueError::class, 'must not contain any null bytes')
        ->and(glob("$dir/*"))->toBe([]);
})->with([
    'cairo_surface_write_to_png' => ['cairo_surface_write_to_png', static fn (string $name): int => cairo_surface_write_to_png(cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1), $name)],
    'cairo_image_surface_create_from_png' => ['cairo_image_surface_create_from_png', static fn (string $name): ?cairo_surface_t => cairo_image_surface_create_from_png($name)],
    'cairo_pdf_surface_create' => ['cairo_pdf_surface_create', static fn (string $name): ?cairo_surface_t => cairo_pdf_surface_create($name, 10, 10)],
    'cairo_ps_surface_create' => ['cairo_ps_surface_create', static fn (string $name): ?cairo_surface_t => cairo_ps_surface_create($name, 10, 10)],
    'cairo_svg_surface_create' => ['cairo_svg_surface_create', static fn (string $name): ?cairo_surface_t => cairo_svg_surface_create($name, 10, 10)],
    'cairo_script_create' => ['cairo_script_create', static fn (string $name): ?cairo_device_t => cairo_script_create($name)],
]);

<?php

declare(strict_types=1);

// cairo's test/pattern-get-type.c, recording-ink-extents.c and recording-ink-extents-overflow.c.

it('reports the type of each kind of pattern', function (): void {
    $surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    $patterns = [
        CAIRO_PATTERN_TYPE_SOLID => cairo_pattern_create_rgb(0.0, 0.1, 0.2),
        CAIRO_PATTERN_TYPE_SURFACE => cairo_pattern_create_for_surface($surface),
        CAIRO_PATTERN_TYPE_LINEAR => cairo_pattern_create_linear(0.0, 0.0, 10.0, 10.0),
        CAIRO_PATTERN_TYPE_RADIAL => cairo_pattern_create_radial(10.0, 10.0, 0.1, 10.0, 10.0, 1.0),
        CAIRO_PATTERN_TYPE_MESH => cairo_pattern_create_mesh(),
    ];
    $rgba = cairo_pattern_create_rgba(0.3, 0.4, 0.5, 0.6);

    expect(cairo_pattern_get_type($rgba))->toBe(CAIRO_PATTERN_TYPE_SOLID);
    foreach ($patterns as $type => $pattern) {
        expect(cairo_pattern_get_type($pattern))->toBe($type);
        cairo_pattern_destroy($pattern);
    }

    cairo_pattern_destroy($rgba);
    cairo_surface_destroy($surface);
});

/** A recording surface (unbounded for null extents) with $draw run on a context of it. */
function ct_recording(?cairo_rectangle_t $extents, callable $draw): cairo_surface_t
{
    $surface = cairo_recording_surface_create(CAIRO_CONTENT_COLOR_ALPHA, $extents);
    $cr = cairo_create($surface);
    $draw($cr);
    cairo_destroy($cr);

    return $surface;
}

/** The ink extents of a recording surface as [x, y, width, height]. */
function ct_ink_extents(cairo_surface_t $surface): array
{
    cairo_recording_surface_ink_extents($surface, $x, $y, $w, $h);

    return [$x, $y, $w, $h];
}

it('measures the ink of bounded and unbounded recordings', function (): void {
    $fill = static function (float $x, float $y, float $w, float $h): Closure {
        return static function (cairo_t $cr) use ($x, $y, $w, $h): void {
            cairo_rectangle($cr, $x, $y, $w, $h);
            cairo_fill($cr);
        };
    };
    $paint = static function (cairo_t $cr): void {
        cairo_paint($cr);
    };
    $bounds = new cairo_rectangle_t(-150, -100, 300, 200);

    $unboundedFill = ct_recording(null, $fill(-300, -150, 900, 600));
    $boundedFill = ct_recording($bounds, $fill(-300, -300, 650, 600));
    $unboundedPaint = ct_recording(null, $paint);
    $boundedPaint = ct_recording($bounds, $paint);

    expect(ct_ink_extents($unboundedFill))->toBe([-300.0, -150.0, 900.0, 600.0])
        ->and(ct_ink_extents($boundedFill))->toBe([-150.0, -100.0, 300.0, 200.0])
        ->and(ct_ink_extents($unboundedPaint))->toBe([(float) -(1 << 23), (float) -(1 << 23), -1.0, -1.0])
        ->and(ct_ink_extents($boundedPaint))->toBe([-150.0, -100.0, 300.0, 200.0]);

    array_map('cairo_surface_destroy', [$unboundedFill, $boundedFill, $unboundedPaint, $boundedPaint]);
});

it('keeps the ink of a recording painted through a huge pattern matrix non-empty', function (): void {
    $source = ct_recording(new cairo_rectangle_t(0, 0, 1, 1), static function (cairo_t $cr): void {
        cairo_rectangle($cr, 0, 0, 1, 1);
        cairo_fill($cr);
        expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    });

    $recording = cairo_recording_surface_create(CAIRO_CONTENT_COLOR_ALPHA, null);
    $cr = cairo_create($recording);
    $pattern = cairo_pattern_create_for_surface($source);
    cairo_surface_destroy($source);

    $matrix = new cairo_matrix_t();
    cairo_matrix_init($matrix, -70000.0, 50000.0, -100000.0, 100000.0, -100000000.0, -50000000.0);
    cairo_pattern_set_matrix($pattern, $matrix);
    expect(cairo_pattern_status($pattern))->toBe(CAIRO_STATUS_SUCCESS);

    cairo_set_source($cr, $pattern);
    cairo_paint($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_pattern_destroy($pattern);
    cairo_destroy($cr);

    [, , $w, $h] = ct_ink_extents($recording);
    expect(cairo_surface_status($recording))->toBe(CAIRO_STATUS_SUCCESS)
        ->and($w)->toBeGreaterThan(0.0)
        ->and($h)->toBeGreaterThan(0.0);
    cairo_surface_destroy($recording);
})->skip(fn (): bool => cairo_version() < 11806, 'cairo 1.18.0 and 1.18.4 record no ink under this matrix; 1.18.6 keeps it');

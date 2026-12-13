<?php

declare(strict_types=1);

// What the binding adds to cairo's two locks, cairo_device_acquire() and cairo_ft_scaled_font_lock_face(): it counts
// the locks PHP holds, refuses an unlock with none held (cairo asserts), and holds a reference on the locked object
// while any lock is held, so it is not destroyed locked (cairo asserts that too).

function ct_script_device(): cairo_device_t
{
    return cairo_script_create_for_stream(static fn (mixed $closure, string $data, int $length): int => CAIRO_STATUS_SUCCESS, null);
}

/**
 * A FreeType scaled font at $size, on a face cairo makes from a fontconfig pattern ext-fontconfig parses and hands
 * over by address. A toy face is FreeType only where cairo has no Quartz fonts: on the Mac it is a Quartz font.
 */
function ct_ft_font(float $size): cairo_scaled_font_t
{
    $matrix = new cairo_matrix_t();
    cairo_matrix_init_scale($matrix, $size, $size);
    $ctm = new cairo_matrix_t();
    cairo_matrix_init_identity($ctm);
    $face = cairo_ft_font_face_create_for_pattern(FcNameParse('sans')->pointer());
    $font = cairo_scaled_font_create($face, $matrix, $ctm, cairo_font_options_create());
    expect(cairo_scaled_font_get_type($font))->toBe(CAIRO_FONT_TYPE_FT);

    return $font;
}

it('releases a device as often as it was acquired, and refuses one release more', function (): void {
    $device = ct_script_device();

    expect(cairo_device_acquire($device))->toBe(CAIRO_STATUS_SUCCESS)
        ->and(cairo_device_acquire($device))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_device_release($device);
    cairo_device_release($device);

    expect(fn () => cairo_device_release($device))
        ->toThrow(ValueError::class, 'cairo_device_release(): Argument #1 ($device) is not acquired: every cairo_device_acquire() on it has been released')
        ->and(cairo_device_status($device))->toBe(CAIRO_STATUS_SUCCESS);
});

it('passes a NULL device and a finished one to cairo, which acquires neither', function (): void {
    $device = ct_script_device();
    cairo_device_finish($device);

    expect(cairo_device_acquire(cairo_device_t::fromPointer(0)))->toBe(CAIRO_STATUS_SUCCESS)
        ->and(cairo_device_acquire($device))->toBe(CAIRO_STATUS_DEVICE_FINISHED)
        ->and(fn () => cairo_device_release($device))->toThrow(ValueError::class, 'is not acquired');
    cairo_device_release(cairo_device_t::fromPointer(0));
});

it('keeps an acquired device alive when PHP drops every reference to it', function (): void {
    $result = ct_child(<<<'PHP'
        $device = cairo_script_create_for_stream(static fn (mixed $closure, string $data, int $length): int => CAIRO_STATUS_SUCCESS, null);
        $surface = cairo_script_surface_create($device, CAIRO_CONTENT_COLOR_ALPHA, 4, 4);
        cairo_device_acquire($device);
        $address = $device->pointer();
        cairo_device_destroy($device);
        cairo_surface_destroy($surface);

        $again = cairo_device_t::fromPointer($address);
        $status = cairo_device_status($again);
        cairo_device_release($again);

        return $status;
    PHP);

    expect($result['signal'])->toBeNull($result['stderr'])
        ->and($result['threw'])->toBeNull()
        ->and($result['result'])->toBe(CAIRO_STATUS_SUCCESS)
        ->and($result['survived'])->toBeTrue();
});

it('unlocks an FT_Face as often as it was locked, through any scaled font on it, and refuses one unlock more', function (): void {
    $small = ct_ft_font(10);
    $large = ct_ft_font(40);

    $face = cairo_ft_scaled_font_lock_face($small);
    expect($face)->not->toBe(0)
        ->and(cairo_ft_scaled_font_lock_face($large))->toBe($face);

    cairo_ft_scaled_font_unlock_face($large);
    cairo_ft_scaled_font_unlock_face($large);

    expect(fn () => cairo_ft_scaled_font_unlock_face($small))
        ->toThrow(ValueError::class, 'cairo_ft_scaled_font_unlock_face(): Argument #1 ($scaled_font) is not locked: every cairo_ft_scaled_font_lock_face() on its FT_Face has been unlocked')
        ->and(cairo_scaled_font_status($small))->toBe(CAIRO_STATUS_SUCCESS);
});

it('keeps a locked FT_Face when PHP drops the scaled font that locked it', function (): void {
    $result = ct_child(<<<'PHP'
        $font = static function (float $size): cairo_scaled_font_t {
            $matrix = new cairo_matrix_t();
            cairo_matrix_init_scale($matrix, $size, $size);
            $ctm = new cairo_matrix_t();
            cairo_matrix_init_identity($ctm);

            return cairo_scaled_font_create(cairo_ft_font_face_create_for_pattern(FcNameParse('sans')->pointer()), $matrix, $ctm, cairo_font_options_create());
        };
        $locked = $font(10);
        $face = cairo_ft_scaled_font_lock_face($locked);
        cairo_scaled_font_destroy($locked);

        $other = $font(40);
        cairo_ft_scaled_font_unlock_face($other);

        return $face !== 0;
    PHP);

    expect($result['signal'])->toBeNull($result['stderr'])
        ->and($result['threw'])->toBeNull()
        ->and($result['result'])->toBeTrue();
});

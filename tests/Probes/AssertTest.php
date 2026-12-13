<?php

declare(strict_types=1);

// Sites cairo-group-content, cairo-device-scale, cairo-device-release and cairo-ft-unlock (outcome 1): cairo
// asserts (abort(), SIGABRT) on these calls, and cairo's default build keeps its assertions. Site cairo-font-face-nil
// (outcome 1): a nil font face has no backend, which the synthesize functions read the type through (SIGSEGV).

const CT_SIGABRT = 6;

beforeEach(fn () => ct_require_probe_build());

dataset('asserting calls', [
    'cairo-group-content' => ['cairo-group-content', <<<'PHP'
        $cr = cairo_create(cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 4, 4));
        cairo_push_group_with_content($cr, 0);

        return 'pushed';
    PHP, 'ValueError: cairo_push_group_with_content(): Argument #2 ($content) must be CAIRO_CONTENT_COLOR, CAIRO_CONTENT_ALPHA or CAIRO_CONTENT_COLOR_ALPHA', CT_SIGABRT],
    'cairo-device-scale' => ['cairo-device-scale', <<<'PHP'
        cairo_surface_set_device_scale(cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 4, 4), 0, 1);

        return 'scaled';
    PHP, 'ValueError: cairo_surface_set_device_scale(): Argument #2 ($x_scale) must not be 0: cairo cannot invert the device scale', CT_SIGABRT],
    'cairo-device-release' => ['cairo-device-release', <<<'PHP'
        $device = cairo_script_create_for_stream(static fn (mixed $closure, string $data, int $length): int => CAIRO_STATUS_SUCCESS, null);
        cairo_device_release($device);

        return 'released';
    PHP, 'ValueError: cairo_device_release(): Argument #1 ($device) is not acquired: every cairo_device_acquire() on it has been released', CT_SIGABRT],
    'cairo-ft-unlock' => ['cairo-ft-unlock', <<<'PHP'
        $cr = cairo_create(cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 4, 4));
        cairo_set_font_face($cr, cairo_ft_font_face_create_for_pattern(FcNameParse('sans')->pointer()));
        $font = cairo_get_scaled_font($cr);
        if (cairo_scaled_font_get_type($font) !== CAIRO_FONT_TYPE_FT) {
            return 'not a FreeType font';
        }
        cairo_ft_scaled_font_unlock_face($font);

        return 'unlocked';
    PHP, 'ValueError: cairo_ft_scaled_font_unlock_face(): Argument #1 ($scaled_font) is not locked: every cairo_ft_scaled_font_lock_face() on its FT_Face has been unlocked', CT_SIGABRT],
    'cairo-font-face-nil' => ['cairo-font-face-nil', <<<'PHP'
        return cairo_ft_font_face_get_synthesize(cairo_toy_font_face_create('sans', 7, 0));
    PHP, 'ValueError: cairo_ft_font_face_get_synthesize(): Argument #1 ($font_face) is a nil font face, which cairo returned for a failed call and has no type to read', CT_SIGSEGV],
]);

it('refuses the call cairo would crash on, and crashes without the refusal', function (string $site, string $code, string $refusal, int $signal): void {
    $kept = ct_child($code);
    $off = ct_child($code, $site);

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe($refusal)
        ->and($off['signal'])->toBe($signal, $off['stderr']);
})->with('asserting calls');

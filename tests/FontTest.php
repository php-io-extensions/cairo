<?php

declare(strict_types=1);

// cairo's test/font-options.c, toy-font-face.c and font-face-get-type.c.

it('takes NULL font options everywhere cairo checks for them', function (): void {
    $null = cairo_font_options_t::fromPointer(0);
    $default = cairo_font_options_create();
    expect(cairo_font_options_status($default))->toBe(CAIRO_STATUS_SUCCESS);

    $nil = cairo_font_options_copy($null);
    expect(cairo_font_options_status($nil))->toBe(CAIRO_STATUS_NO_MEMORY);

    expect(cairo_font_options_equal($default, $default))->toBeTrue()
        ->and(cairo_font_options_equal($default, $nil))->toBeFalse()
        ->and(cairo_font_options_equal($null, $nil))->toBeFalse()
        ->and(cairo_font_options_equal($nil, $nil))->toBeFalse()
        ->and(cairo_font_options_equal($default, $null))->toBeFalse()
        ->and(cairo_font_options_equal($null, $default))->toBeFalse();

    expect(cairo_font_options_hash($default))->toBe(cairo_font_options_hash($nil))
        ->and(cairo_font_options_hash($null))->toBe(cairo_font_options_hash($nil))
        ->and(cairo_font_options_hash($default))->toBe(cairo_font_options_hash($null));

    cairo_font_options_merge($null, $null);
    cairo_font_options_merge($default, $null);
    cairo_font_options_merge($default, $nil);

    cairo_font_options_set_antialias($null, CAIRO_ANTIALIAS_DEFAULT);
    cairo_font_options_get_antialias($null);
    expect(cairo_font_options_get_antialias($default))->toBe(CAIRO_ANTIALIAS_DEFAULT);

    cairo_font_options_set_subpixel_order($null, CAIRO_SUBPIXEL_ORDER_DEFAULT);
    cairo_font_options_get_subpixel_order($null);
    expect(cairo_font_options_get_subpixel_order($default))->toBe(CAIRO_SUBPIXEL_ORDER_DEFAULT);

    cairo_font_options_set_hint_style($null, CAIRO_HINT_STYLE_DEFAULT);
    cairo_font_options_get_hint_style($null);
    expect(cairo_font_options_get_hint_style($default))->toBe(CAIRO_HINT_STYLE_DEFAULT);

    cairo_font_options_set_hint_metrics($null, CAIRO_HINT_METRICS_DEFAULT);
    cairo_font_options_get_hint_metrics($null);
    expect(cairo_font_options_get_hint_metrics($default))->toBe(CAIRO_HINT_METRICS_DEFAULT);

    cairo_font_options_set_color_palette($null, CAIRO_COLOR_PALETTE_DEFAULT);
    cairo_font_options_get_color_palette($null);
    expect(cairo_font_options_get_color_palette($default))->toBe(CAIRO_COLOR_PALETTE_DEFAULT);

    cairo_font_options_destroy($null);
    cairo_font_options_destroy($default);
    cairo_font_options_destroy($nil);

    // Fonts made with NULL options.
    $cr = ct_context(0, 0, CAIRO_FORMAT_RGB24);
    $identity = new cairo_matrix_t();
    cairo_matrix_init_identity($identity);
    $scaled = cairo_scaled_font_create(cairo_get_font_face($cr), $identity, $identity, $null);
    expect(cairo_scaled_font_status($scaled))->toBe(CAIRO_STATUS_NULL_POINTER);
    cairo_scaled_font_get_font_options($scaled, $null);
    cairo_scaled_font_destroy($scaled);

    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_get_font_options($cr, $null);
    cairo_set_font_options($cr, $null);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_NULL_POINTER);
    cairo_destroy($cr);
});

/** [type, family, slant, weight, status] of a toy font face. */
function ct_toy(cairo_font_face_t $face): array
{
    return [
        cairo_font_face_get_type($face), cairo_toy_font_face_get_family($face),
        cairo_toy_font_face_get_slant($face), cairo_toy_font_face_get_weight($face), cairo_font_face_status($face),
    ];
}

it('makes toy font faces, and nil faces with the default family for bad arguments', function (): void {
    // cairo's default family is its toy backend's (cairoint.h, CAIRO_FONT_FAMILY_DEFAULT): "Helvetica" where it has
    // Quartz fonts, as the Mac's does, and "" where FreeType is the toy backend.
    $cr = ct_context(0, 0, CAIRO_FORMAT_RGB24);
    $default = cairo_scaled_font_get_type(cairo_get_scaled_font($cr)) === CAIRO_FONT_TYPE_QUARTZ ? 'Helvetica' : '';

    $face = cairo_font_face_reference(cairo_get_font_face($cr));
    [$type, $family, $slant, $weight, $status] = ct_toy($face);
    expect([$type, $slant, $weight, $status])->toBe([CAIRO_FONT_TYPE_TOY, CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL, CAIRO_STATUS_SUCCESS])
        ->and($family)->toBeString();
    cairo_font_face_destroy($face);

    cairo_select_font_face($cr, 'bizarre', CAIRO_FONT_SLANT_OBLIQUE, CAIRO_FONT_WEIGHT_BOLD);
    $face = cairo_font_face_reference(cairo_get_font_face($cr));
    expect(ct_toy($face))->toBe([CAIRO_FONT_TYPE_TOY, 'bizarre', CAIRO_FONT_SLANT_OBLIQUE, CAIRO_FONT_WEIGHT_BOLD, CAIRO_STATUS_SUCCESS]);
    cairo_font_face_destroy($face);

    $face = cairo_toy_font_face_create('bozarre', CAIRO_FONT_SLANT_OBLIQUE, CAIRO_FONT_WEIGHT_BOLD);
    expect(ct_toy($face))->toBe([CAIRO_FONT_TYPE_TOY, 'bozarre', CAIRO_FONT_SLANT_OBLIQUE, CAIRO_FONT_WEIGHT_BOLD, CAIRO_STATUS_SUCCESS]);
    cairo_font_face_destroy($face);

    $nil = [CAIRO_FONT_TYPE_TOY, $default, CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL];

    $face = cairo_toy_font_face_create(null, CAIRO_FONT_SLANT_OBLIQUE, CAIRO_FONT_WEIGHT_BOLD);
    expect(ct_toy($face))->toBe([...$nil, CAIRO_STATUS_NULL_POINTER]);
    cairo_font_face_destroy($face);

    $face = cairo_toy_font_face_create("\xff", CAIRO_FONT_SLANT_OBLIQUE, CAIRO_FONT_WEIGHT_BOLD);
    expect(ct_toy($face))->toBe([...$nil, CAIRO_STATUS_INVALID_STRING]);
    cairo_font_face_destroy($face);

    $face = cairo_toy_font_face_create('sans', -1, CAIRO_FONT_WEIGHT_BOLD);
    expect(ct_toy($face))->toBe([...$nil, CAIRO_STATUS_INVALID_SLANT]);
    cairo_font_face_destroy($face);

    $face = cairo_toy_font_face_create('sans', CAIRO_FONT_SLANT_OBLIQUE, -1);
    expect(ct_toy($face))->toBe([...$nil, CAIRO_STATUS_INVALID_WEIGHT]);
    cairo_font_face_destroy($face);

    cairo_destroy($cr);
});

it('gives the scaled font of a toy face that same face', function (): void {
    $surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    $cr = cairo_create($surface);
    cairo_select_font_face($cr, '@cairo: Sans', CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);

    $face = cairo_get_font_face($cr);
    expect(cairo_font_face_get_type($face))->toBe(CAIRO_FONT_TYPE_TOY)
        ->and(cairo_scaled_font_get_font_face(cairo_get_scaled_font($cr))->pointer())->toBe($face->pointer());

    cairo_destroy($cr);
    cairo_surface_destroy($surface);
});

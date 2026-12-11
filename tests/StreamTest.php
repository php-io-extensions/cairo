<?php

declare(strict_types=1);

// cairo's test/create-for-stream.c, bug-277.c, svg-surface.c, multi-page.c, pdf-features.c and ps-features.c.
// The last four ask a person to look at the files; the ports check the status and what the files hold.

const CT_POINTS = 3 * 72.0;

/** create-for-stream.c's drawing: a rectangle inset by a tenth, filled, then the page shown. */
function ct_draw_page(cairo_surface_t $surface): void
{
    $cr = cairo_create($surface);
    $w = (int) CT_POINTS;
    $h = (int) CT_POINTS;
    cairo_rectangle($cr, $w / 10.0, $h / 10.0, $w - 2 * $w / 10.0, $h - 2 * $h / 10.0);
    cairo_fill($cr);
    cairo_show_page($cr);
    cairo_destroy($cr);
}

dataset('vector backends', [
    'ps' => ['cairo_ps_surface_create', 'cairo_ps_surface_create_for_stream', 'ps'],
    'pdf' => ['cairo_pdf_surface_create', 'cairo_pdf_surface_create_for_stream', 'pdf'],
    'svg' => ['cairo_svg_surface_create', 'cairo_svg_surface_create_for_stream', 'svg'],
]);

it('writes the same bytes to a stream as to a file, and passes write errors on', function (string $fileCtor, string $streamCtor, string $ext): void {
    // A writer that fails: the surface takes the error when it is finished.
    $surface = $streamCtor(static fn (mixed $closure, string $data, int $length): int => CAIRO_STATUS_WRITE_ERROR, null, CT_POINTS, CT_POINTS);
    expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_SUCCESS);
    ct_draw_page($surface);
    cairo_surface_finish($surface);
    expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_WRITE_ERROR);
    cairo_surface_destroy($surface);

    // A file that fails to take the bytes, where the system has one.
    if (is_writable('/dev/full')) {
        $surface = $fileCtor('/dev/full', CT_POINTS, CT_POINTS);
        cairo_surface_finish($surface);
        expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_WRITE_ERROR);
        cairo_surface_destroy($surface);
    }

    $streamed = (object) ['bytes' => ''];
    $surface = $streamCtor(static function (object $out, string $data, int $length): int {
        $out->bytes .= $data;

        return CAIRO_STATUS_SUCCESS;
    }, $streamed, CT_POINTS, CT_POINTS);
    expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_SUCCESS);
    ct_draw_page($surface);
    cairo_surface_destroy($surface);

    $file = ct_scratch()."/create-for-stream.out.$ext";
    $surface = $fileCtor($file, CT_POINTS, CT_POINTS);
    expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_SUCCESS);
    ct_draw_page($surface);
    cairo_surface_destroy($surface);

    expect($streamed->bytes)->not->toBe('')
        ->and(substr(file_get_contents($file), 0, strlen($streamed->bytes)))->toBe($streamed->bytes);
})->with('vector backends');

it('writes nothing to a script stream after the device is finished', function (): void {
    $state = (object) ['finished' => false, 'late' => false];
    $device = cairo_script_create_for_stream(static function (object $state, string $data, int $length): int {
        if ($state->finished) {
            $state->late = true;
        }

        return CAIRO_STATUS_SUCCESS;
    }, $state);

    $recording = cairo_recording_surface_create(CAIRO_CONTENT_COLOR, null);
    $cr = cairo_create($recording);
    cairo_move_to($cr, 0, 0);
    cairo_line_to($cr, 10, 0);
    cairo_stroke($cr);
    cairo_destroy($cr);

    $script = cairo_script_surface_create($device, CAIRO_CONTENT_COLOR, 5, 5);
    $cr = cairo_create($script);
    cairo_set_source_surface($cr, $recording, 0, 0);
    cairo_paint($cr);
    cairo_destroy($cr);
    cairo_surface_destroy($script);

    cairo_device_finish($device);
    $state->finished = true;
    cairo_device_destroy($device);
    cairo_surface_destroy($recording);

    expect($state->late)->toBeFalse();
});

/** multi-page.c's smiley, smiling by $ratio (0 to 1). */
function ct_smiley(cairo_t $cr, float $width, float $height, float $ratio): void
{
    $stroke = 0.04;
    $theta = M_PI / 4 * $ratio;
    $dx = sqrt(0.005) * cos($theta);
    $dy = sqrt(0.005) * sin($theta);
    $size = min($width, $height);

    cairo_save($cr);
    cairo_translate($cr, ($width - $size) / 2.0, ($height - $size) / 2.0);
    cairo_scale($cr, $size, $size);
    cairo_arc($cr, 0.5, 0.5, 0.5 - $stroke, 0, 2 * M_PI);
    cairo_set_source_rgb($cr, 1, 1, 0);
    cairo_fill_preserve($cr);
    cairo_set_source_rgb($cr, 0, 0, 0);
    cairo_set_line_width($cr, $stroke / 2.0);
    cairo_stroke($cr);
    cairo_set_line_width($cr, $stroke);
    cairo_arc($cr, 0.3, 0.4, $stroke, 0, 2 * M_PI);
    cairo_fill($cr);
    cairo_arc($cr, 0.7, 0.4, $stroke, 0, 2 * M_PI);
    cairo_fill($cr);
    cairo_move_to($cr, 0.35 - $dx, 0.75 - $dy);
    cairo_curve_to($cr, 0.35 + $dx, 0.75 + $dy, 0.65 - $dx, 0.75 + $dy, 0.65 + $dx, 0.75 - $dy);
    cairo_stroke($cr);
    cairo_restore($cr);
}

it('writes an SVG of a smiley', function (): void {
    $file = ct_scratch().'/svg-surface.out.svg';
    $surface = cairo_svg_surface_create($file, CT_POINTS, CT_POINTS);
    expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_SUCCESS);

    // svg-surface.c draws the smiley with its own smile; the shapes are the same calls.
    $cr = cairo_create($surface);
    cairo_scale($cr, CT_POINTS, CT_POINTS);
    cairo_arc($cr, 0.5, 0.5, 0.5 - 0.04, 0, 2 * M_PI);
    cairo_set_source_rgb($cr, 1, 1, 0);
    cairo_save($cr);
    cairo_fill($cr);
    cairo_restore($cr);
    cairo_set_source_rgb($cr, 0, 0, 0);
    cairo_set_line_width($cr, 0.04 / 2.0);
    cairo_stroke($cr);
    cairo_set_line_width($cr, 0.04);
    cairo_arc($cr, 0.3, 0.4, 0.04, 0, 2 * M_PI);
    cairo_fill($cr);
    cairo_arc($cr, 0.7, 0.4, 0.04, 0, 2 * M_PI);
    cairo_fill($cr);
    cairo_move_to($cr, 0.3, 0.7);
    cairo_curve_to($cr, 0.4, 0.8, 0.6, 0.8, 0.7, 0.7);
    cairo_stroke($cr);
    cairo_show_page($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_destroy($cr);
    cairo_surface_destroy($surface);

    expect(file_get_contents($file))->toStartWith('<?xml')
        ->toContain('<svg ');
});

it('writes six pages of smileys to PostScript and to PDF, the last one copied', function (): void {
    $dir = ct_scratch();
    foreach (['ps' => 'cairo_ps_surface_create', 'pdf' => 'cairo_pdf_surface_create'] as $ext => $ctor) {
        $surface = $ctor("$dir/multi-page.out.$ext", CT_POINTS, CT_POINTS);
        expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_SUCCESS);

        $cr = cairo_create($surface);
        for ($i = 0; $i < 5; $i++) {
            ct_smiley($cr, CT_POINTS, CT_POINTS, $i / 4);
            if ($i === 4) {
                cairo_copy_page($cr);
            }
            cairo_show_page($cr);
        }
        expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
        cairo_destroy($cr);
        cairo_surface_destroy($surface);
    }

    // The PDF is 1.7 with its page tree in a compressed object stream; the PostScript states its page count.
    expect(file_get_contents("$dir/multi-page.out.ps"))->toStartWith('%!PS')
        ->toContain('%%Pages: 6')
        ->and(file_get_contents("$dir/multi-page.out.pdf"))->toStartWith('%PDF-1.7')
        ->toEndWith("%%EOF\n");
});

/** pdf-features.c and ps-features.c's pages: [size name, alias, orientation, width, height] in points. */
function ct_feature_pages(): array
{
    $in = static fn (float $v): float => $v * 72.0;
    $mm = static fn (float $v): float => $v / 25.4 * 72.0;
    $pages = [];
    foreach ([
        ['na_letter_8.5x11in', 'letter', $in(8.5), $in(11)],
        ['iso_a4_210x297mm', 'a4', $mm(210), $mm(297)],
        ['iso_a5_148x210mm', 'a5', $mm(148), $mm(210)],
        ['iso_a6_105x148mm', 'a6', $mm(105), $mm(148)],
        ['iso_a7_74x105mm', 'a7', $mm(74), $mm(105)],
        ['iso_a8_52x74mm', 'a8', $mm(52), $mm(74)],
        ['iso_a9_37x52mm', 'a9', $mm(37), $mm(52)],
        ['iso_a10_26x37mm', 'a10', $mm(26), $mm(37)],
    ] as [$name, $alias, $w, $h]) {
        $pages[] = [$name, $alias, 'portrait', $w, $h];
        $pages[] = [$name, $alias, 'landscape', $h, $w];
    }

    return $pages;
}

/** Shows "<size> - <orientation>" at the top left of the page, in the twin font. */
function ct_feature_text(cairo_t $cr, array $page): void
{
    cairo_move_to($cr, 12, 12);
    cairo_show_text($cr, $page[0]);
    cairo_show_text($cr, ' - ');
    cairo_show_text($cr, $page[2]);
    cairo_show_page($cr);
}

it('writes a PDF page in each paper size and orientation', function (): void {
    $file = ct_scratch().'/pdf-features.out.pdf';
    $surface = cairo_pdf_surface_create($file, 8.5 * 72.0, 11 * 72.0);
    $cr = cairo_create($surface);
    cairo_select_font_face($cr, '@cairo: Sans', CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size($cr, 12);

    $pages = ct_feature_pages();
    foreach ($pages as $page) {
        cairo_pdf_surface_set_size($surface, $page[3], $page[4]);
        ct_feature_text($cr, $page);
    }
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_destroy($cr);
    cairo_surface_destroy($surface);

    expect(file_get_contents($file))->toStartWith('%PDF-1.7')
        ->toEndWith("%%EOF\n");
});

it('writes a PostScript page in each paper size and orientation, with the DSC comments given', function (): void {
    $file = ct_scratch().'/ps-features.out.ps';
    $surface = cairo_ps_surface_create($file, 0, 0);
    cairo_ps_surface_dsc_comment($surface, '%%Title: ps-features');
    cairo_ps_surface_dsc_comment($surface, '%%Copyright: Copyright (C) 2006 Red Hat, Inc.');
    cairo_ps_surface_dsc_begin_setup($surface);
    cairo_ps_surface_dsc_comment($surface, '%%IncludeFeature: *PageSize letter');
    cairo_ps_surface_dsc_comment($surface, '%%IncludeFeature: *MediaColor White');

    $cr = cairo_create($surface);
    cairo_select_font_face($cr, '@cairo: Sans', CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size($cr, 12);

    $pages = ct_feature_pages();
    foreach ($pages as $i => $page) {
        cairo_ps_surface_set_size($surface, $page[3], $page[4]);
        cairo_ps_surface_dsc_begin_page_setup($surface);
        cairo_ps_surface_dsc_comment($surface, '%IncludeFeature: *PageSize '.$page[1]);
        if ($i % 2) {
            cairo_ps_surface_dsc_comment($surface, '%IncludeFeature: *MediaType Glossy');
        }
        ct_feature_text($cr, $page);
    }
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_destroy($cr);
    cairo_surface_destroy($surface);

    expect(file_get_contents($file))->toStartWith('%!PS')
        ->toContain('%%Title: ps-features')
        ->toContain('%IncludeFeature: *PageSize a10')
        ->toContain('%IncludeFeature: *MediaType Glossy')
        ->toContain('%%Pages: '.count($pages));
});

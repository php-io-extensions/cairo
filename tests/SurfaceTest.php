<?php

declare(strict_types=1);

// cairo's test/user-data.c, create-from-broken-png-stream.c, png.c, mime-surface-api.c and error-setters.c.

it('keeps user data under each key and calls each destroy once', function (): void {
    $key1 = new cairo_user_data_key_t();
    $key2 = new cairo_user_data_key_t();
    $data1 = (object) ['v' => 0];
    $data2 = (object) ['v' => 0];
    $destroy1 = static function (object $p): void {
        $p->v = 1;
    };
    $destroy2 = static function (object $p): void {
        $p->v = 2;
    };

    $surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    expect(cairo_surface_set_user_data($surface, $key1, $data1, $destroy1))->toBe(CAIRO_STATUS_SUCCESS)
        ->and(cairo_surface_set_user_data($surface, $key2, $data2, $destroy2))->toBe(CAIRO_STATUS_SUCCESS)
        ->and(cairo_surface_get_user_data($surface, $key1))->toBe($data1);

    expect(cairo_surface_set_user_data($surface, $key1, null, null))->toBe(CAIRO_STATUS_SUCCESS)
        ->and(cairo_surface_get_user_data($surface, $key1))->toBeNull()
        ->and($data1->v)->toBe(1)
        ->and($data2->v)->toBe(0);

    expect(cairo_surface_set_user_data($surface, $key2, null, null))->toBe(CAIRO_STATUS_SUCCESS)
        ->and($data2->v)->toBe(2);

    $data1->v = 0;
    expect(cairo_surface_set_user_data($surface, $key1, $data1, null))->toBe(CAIRO_STATUS_SUCCESS)
        ->and(cairo_surface_set_user_data($surface, $key1, null, null))->toBe(CAIRO_STATUS_SUCCESS)
        ->and($data1->v)->toBe(0)
        ->and(cairo_surface_get_user_data($surface, $key1))->toBeNull();

    expect(cairo_surface_set_user_data($surface, $key1, $data1, $destroy1))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_surface_destroy($surface);
    expect($data1->v)->toBe(1)
        ->and($data2->v)->toBe(2);
});

it('fails a PNG stream that ends inside its header with a PNG error', function (): void {
    $broken = pack('C*',
        0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d,
        0x49, 0x48, 0x44, 0x52, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x02,
        0x08, 0x02, 0x00, 0x00, 0x00, 0xfd, 0xd4, 0x9a, 0xff, 0x00, 0x00, 0x00,
    );
    $offset = 0;
    $read = static function (mixed $closure, mixed &$data, int $length) use ($broken, &$offset): int {
        if (strlen($broken) - $offset < $length) {
            return CAIRO_STATUS_READ_ERROR;
        }
        $data = substr($broken, $offset, $length);
        $offset += $length;

        return CAIRO_STATUS_SUCCESS;
    };

    $surface = cairo_image_surface_create_from_png_stream($read, null);
    expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_PNG_ERROR);
    cairo_surface_destroy($surface);
})->skip(fn (): bool => cairo_version() < 11804, 'cairo 1.18.0 answers this short stream with CAIRO_STATUS_NO_MEMORY; 1.18.4 and later answer the PNG error');

it('round-trips an ARGB32 and an RGB24 pixel through a PNG file', function (): void {
    $file = ct_scratch().'/png.out.png';
    $pixel = posi_mem_alloc(4);
    posi_mem_write($pixel, pack('V', 0xdeadbede));

    $surface0 = cairo_image_surface_create_for_data($pixel, CAIRO_FORMAT_ARGB32, 1, 1, 4);
    expect(cairo_surface_write_to_png($surface0, $file))->toBe(CAIRO_STATUS_SUCCESS);
    $surface1 = cairo_image_surface_create_from_png($file);
    expect(cairo_surface_status($surface1))->toBe(CAIRO_STATUS_SUCCESS)
        ->and(cairo_image_surface_get_format($surface1))->toBe(cairo_image_surface_get_format($surface0))
        ->and(cairo_image_surface_get_width($surface1))->toBe(1)
        ->and(cairo_image_surface_get_height($surface1))->toBe(1)
        ->and(unpack('V', ct_bytes_at(cairo_image_surface_get_data($surface1), 4))[1])->toBe(0xdeadbede);
    cairo_surface_destroy($surface0);
    cairo_surface_destroy($surface1);

    $surface0 = cairo_image_surface_create_for_data($pixel, CAIRO_FORMAT_RGB24, 1, 1, 4);
    expect(cairo_surface_write_to_png($surface0, $file))->toBe(CAIRO_STATUS_SUCCESS);
    $surface1 = cairo_image_surface_create_from_png($file);
    expect(cairo_surface_status($surface1))->toBe(CAIRO_STATUS_SUCCESS)
        ->and(cairo_image_surface_get_format($surface1))->toBe(CAIRO_FORMAT_RGB24)
        ->and(unpack('V', cairo_image_surface_get_data($surface1, true))[1] & 0x00ffffff)->toBe(0xdeadbede & 0x00ffffff);
    cairo_surface_destroy($surface0);
    cairo_surface_destroy($surface1);

    posi_mem_free($pixel);
});

it('keeps mime data until it is replaced, then calls its destroy', function (): void {
    $mime = 'text/x-uri';
    $data1 = 'https://www.cairographics.org';
    $data2 = 'https://cairographics.org/examples/';
    $called1 = (object) ['v' => false];
    $called2 = (object) ['v' => false];
    $destroy = static function (object $called): void {
        $called->v = true;
    };

    $surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 0, 0);
    expect(cairo_surface_status($surface))->toBe(CAIRO_STATUS_SUCCESS);

    cairo_surface_get_mime_data($surface, $mime, $data, $length);
    expect([$data, $length])->toBe([null, 0]);

    expect(cairo_surface_set_mime_data($surface, $mime, $data1, strlen($data1), $destroy, $called1))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_surface_get_mime_data($surface, $mime, $data, $length);
    expect([$data, $length])->toBe([$data1, strlen($data1)])
        ->and($called1->v)->toBeFalse();

    expect(cairo_surface_set_mime_data($surface, $mime, $data2, strlen($data2), $destroy, $called2))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_surface_get_mime_data($surface, $mime, $data, $length);
    expect([$data, $length])->toBe([$data2, strlen($data2)])
        ->and($called1->v)->toBeTrue()
        ->and($called2->v)->toBeFalse();

    expect(cairo_surface_set_mime_data($surface, $mime, null, 0, null, null))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_surface_get_mime_data($surface, $mime, $data, $length);
    expect([$data, $length])->toBe([null, 0])
        ->and($called2->v)->toBeTrue();

    cairo_surface_destroy($surface);
});

it('leaves the error surface untouched by every setter', function (): void {
    $surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 0x7fffffff, 0x7fffffff);
    $status = cairo_surface_status($surface);
    expect($status)->not->toBe(CAIRO_STATUS_SUCCESS);

    cairo_pdf_surface_restrict_to_version($surface, CAIRO_PDF_VERSION_1_4);
    cairo_pdf_surface_set_size($surface, 0, 0);
    cairo_ps_surface_set_eps($surface, false);
    cairo_ps_surface_set_size($surface, 0, 0);
    cairo_ps_surface_restrict_to_level($surface, CAIRO_PS_LEVEL_2);
    cairo_ps_surface_dsc_comment($surface, null);
    cairo_ps_surface_dsc_begin_setup($surface);
    cairo_ps_surface_dsc_begin_page_setup($surface);
    cairo_surface_set_mime_data($surface, CAIRO_MIME_TYPE_PNG, null, 0, null, null);
    cairo_surface_set_device_offset($surface, 0, 0);
    cairo_surface_set_fallback_resolution($surface, 0, 0);

    expect(cairo_surface_status($surface))->toBe($status);
    cairo_surface_destroy($surface);
});

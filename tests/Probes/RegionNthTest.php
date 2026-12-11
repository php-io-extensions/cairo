<?php

declare(strict_types=1);

// Site cairo-region-nth (outcome 1): cairo_region_get_rectangle indexes pixman's box array with nth unchecked
// (cairo-region.c:476) unless the region is in error. Two disjoint rectangles make pixman allocate a header and
// exactly two boxes, so the third box is the first bytes past the allocation.

beforeEach(function (): void {
    ct_require_probe_build();
    ct_require_guard_pages();
});

it('refuses an index past the last rectangle, which reads past pixman\'s boxes (SIGBUS or SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $region = cairo_region_create_rectangles([
            new cairo_rectangle_int_t(0, 0, 1, 1),
            new cairo_rectangle_int_t(10, 10, 1, 1),
        ], 2);
        $rectangle = new cairo_rectangle_int_t();
        cairo_region_get_rectangle($region, cairo_region_num_rectangles($region), $rectangle);

        return [$rectangle->x, $rectangle->y, $rectangle->width, $rectangle->height];
    PHP;

    $kept = ct_child($code);
    $off = ct_child($code, 'cairo-region-nth');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: cairo_region_get_rectangle(): Argument #2 ($nth) must be between 0 and 1, the region\'s rectangles less one')
        ->and($off['signal'])->toBeIn([CT_SIGBUS, CT_SIGSEGV]);
});

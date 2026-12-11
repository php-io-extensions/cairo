<?php

declare(strict_types=1);

// cairo's test/path-currentpoint.c, group-state.c, get-clip.c, in-fill-trapezoid.c and in-fill-empty-trapezoid.c.

/** Asserts the current point, then that copying the path out and appending it back keeps it (path-currentpoint.c). */
function ct_assert_point_maintained(cairo_t $cr, float $x, float $y): void
{
    expect(cairo_has_current_point($cr))->toBeTrue();
    cairo_get_current_point($cr, $px, $py);
    expect([$px, $py])->toBe([$x, $y]);

    $path = cairo_copy_path($cr);
    cairo_new_path($cr);
    cairo_rectangle($cr, 5, 5, 10, 20);
    cairo_stroke($cr);
    cairo_new_path($cr);
    cairo_append_path($cr, $path);
    cairo_path_destroy($path);

    expect(cairo_has_current_point($cr))->toBeTrue();
    cairo_get_current_point($cr, $px, $py);
    expect([$px, $py])->toBe([$x, $y]);
}

it('keeps the current point through copy_path and append_path', function (): void {
    $cr = ct_context(20, 20);

    cairo_new_path($cr);
    cairo_move_to($cr, 1.0, 2.0);
    ct_assert_point_maintained($cr, 1.0, 2.0);

    cairo_line_to($cr, 4.0, 5.0);
    cairo_move_to($cr, 2.0, 1.0);
    ct_assert_point_maintained($cr, 2.0, 1.0);

    cairo_move_to($cr, 5, 5);
    cairo_arc($cr, 5, 5, 10, 0, M_PI / 3);
    cairo_close_path($cr);
    ct_assert_point_maintained($cr, 5.0, 5.0);

    cairo_destroy($cr);
});

it('fails restore inside a group and pop_group inside a save', function (): void {
    $cr = ct_context(1, 1);
    cairo_save($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_push_group($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_restore($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_INVALID_RESTORE);
    cairo_destroy($cr);

    $cr = ct_context(1, 1);
    cairo_push_group($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_save($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_pop_group_to_source($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_INVALID_POP_GROUP);
    cairo_destroy($cr);
});

/** The rectangles of a clip list as [x, y, width, height] lists. */
function ct_clip_rects(cairo_rectangle_list_t $list): array
{
    return array_map(static fn (cairo_rectangle_t $r): array => [$r->x, $r->y, $r->width, $r->height], $list->rectangles);
}

/** The clip extents as [x, y, width, height]. */
function ct_clip_extents(cairo_t $cr): array
{
    cairo_clip_extents($cr, $x1, $y1, $x2, $y2);

    return [$x1, $y1, $x2 - $x1, $y2 - $y1];
}

it('lists the clip as rectangles, or says it cannot', function (): void {
    $cr = ct_context(100, 100);

    $list = cairo_copy_clip_rectangle_list($cr);
    expect($list->status)->toBe(CAIRO_STATUS_SUCCESS)
        ->and($list->num_rectangles)->toBe(1)
        ->and(ct_clip_rects($list))->toBe([[0.0, 0.0, 100.0, 100.0]])
        ->and(ct_clip_extents($cr))->toBe([0.0, 0.0, 100.0, 100.0]);
    cairo_rectangle_list_destroy($list);

    // Clip beyond surface extents.
    cairo_save($cr);
    cairo_rectangle($cr, -10, -10, 120, 120);
    cairo_clip($cr);
    $list = cairo_copy_clip_rectangle_list($cr);
    expect(ct_clip_rects($list))->toBe([[0.0, 0.0, 100.0, 100.0]])
        ->and(ct_clip_extents($cr))->toBe([0.0, 0.0, 100.0, 100.0]);
    cairo_rectangle_list_destroy($list);
    cairo_restore($cr);

    // Simple clip rect.
    cairo_save($cr);
    cairo_rectangle($cr, 10, 10, 80, 80);
    cairo_clip($cr);
    $list = cairo_copy_clip_rectangle_list($cr);
    expect(ct_clip_rects($list))->toBe([[10.0, 10.0, 80.0, 80.0]])
        ->and(ct_clip_extents($cr))->toBe([10.0, 10.0, 80.0, 80.0]);
    cairo_rectangle_list_destroy($list);
    cairo_restore($cr);

    // All clipped out: no rectangles, empty extents.
    cairo_save($cr);
    cairo_clip($cr);
    $list = cairo_copy_clip_rectangle_list($cr);
    [, , $w, $h] = ct_clip_extents($cr);
    expect($list->status)->toBe(CAIRO_STATUS_SUCCESS)
        ->and($list->num_rectangles)->toBe(0)
        ->and([$w, $h])->toBe([0.0, 0.0]);
    cairo_rectangle_list_destroy($list);
    cairo_restore($cr);

    // Two clip rects.
    cairo_save($cr);
    cairo_rectangle($cr, 10, 10, 10, 10);
    cairo_rectangle($cr, 20, 20, 10, 10);
    cairo_clip($cr);
    cairo_rectangle($cr, 15, 15, 10, 10);
    cairo_clip($cr);
    $list = cairo_copy_clip_rectangle_list($cr);
    expect($list->num_rectangles)->toBe(2)
        ->and(ct_clip_rects($list))->toContain([15.0, 15.0, 5.0, 5.0], [20.0, 20.0, 5.0, 5.0])
        ->and(ct_clip_extents($cr))->toBe([15.0, 15.0, 10.0, 10.0]);
    cairo_rectangle_list_destroy($list);
    cairo_restore($cr);

    // Nonrectangular clip.
    cairo_save($cr);
    cairo_move_to($cr, 0, 0);
    cairo_line_to($cr, 100, 100);
    cairo_line_to($cr, 100, 0);
    cairo_close_path($cr);
    cairo_clip($cr);
    $list = cairo_copy_clip_rectangle_list($cr);
    expect($list->status)->toBe(CAIRO_STATUS_CLIP_NOT_REPRESENTABLE)
        ->and(ct_clip_extents($cr))->toBe([0.0, 0.0, 100.0, 100.0]);
    cairo_rectangle_list_destroy($list);
    cairo_restore($cr);

    // User space, simple scale, getting clip with same transform.
    cairo_save($cr);
    cairo_scale($cr, 2, 2);
    cairo_rectangle($cr, 5, 5, 40, 40);
    cairo_clip($cr);
    $list = cairo_copy_clip_rectangle_list($cr);
    expect(ct_clip_rects($list))->toBe([[5.0, 5.0, 40.0, 40.0]])
        ->and(ct_clip_extents($cr))->toBe([5.0, 5.0, 40.0, 40.0]);
    cairo_rectangle_list_destroy($list);
    cairo_restore($cr);

    // User space, simple scale, getting clip with no transform.
    cairo_save($cr);
    cairo_save($cr);
    cairo_scale($cr, 2, 2);
    cairo_rectangle($cr, 5, 5, 40, 40);
    cairo_restore($cr);
    cairo_clip($cr);
    $list = cairo_copy_clip_rectangle_list($cr);
    expect(ct_clip_rects($list))->toBe([[10.0, 10.0, 80.0, 80.0]])
        ->and(ct_clip_extents($cr))->toBe([10.0, 10.0, 80.0, 80.0]);
    cairo_rectangle_list_destroy($list);
    cairo_restore($cr);

    // User space, rotation, getting clip with no transform.
    cairo_save($cr);
    cairo_save($cr);
    cairo_rotate($cr, 12);
    cairo_rectangle($cr, 5, 5, 40, 40);
    cairo_restore($cr);
    cairo_clip($cr);
    $list = cairo_copy_clip_rectangle_list($cr);
    expect($list->status)->toBe(CAIRO_STATUS_CLIP_NOT_REPRESENTABLE);
    cairo_rectangle_list_destroy($list);

    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);
    cairo_destroy($cr);
});

it('finds points inside and outside fills, under both fill rules', function (): void {
    $cr = ct_context(0, 0);
    cairo_set_fill_rule($cr, CAIRO_FILL_RULE_EVEN_ODD);

    // Simple rectangle, its vertices and its edges.
    cairo_new_path($cr);
    cairo_rectangle($cr, -10, -10, 20, 20);
    foreach ([[0, 0], [-10, -10], [-10, 10], [10, -10], [10, 10], [-10, 0], [0, -10], [10, 0], [0, 10]] as [$x, $y]) {
        expect(cairo_in_fill($cr, $x, $y))->toBeTrue();
    }

    // Simple circle.
    cairo_new_path($cr);
    cairo_arc($cr, 0, 0, 10, 0, 2 * M_PI);
    expect(cairo_in_fill($cr, 0, 0))->toBeTrue();

    // Holey rectangle.
    cairo_new_path($cr);
    cairo_rectangle($cr, -10, -10, 20, 20);
    cairo_rectangle($cr, -5, -5, 10, 10);
    expect(cairo_in_fill($cr, 0, 0))->toBeFalse();

    // Holey circle.
    cairo_new_path($cr);
    cairo_arc($cr, 0, 0, 10, 0, 2 * M_PI);
    cairo_arc($cr, 0, 0, 5, 0, 2 * M_PI);
    expect(cairo_in_fill($cr, 0, 0))->toBeFalse();

    cairo_set_fill_rule($cr, CAIRO_FILL_RULE_WINDING);

    // Simple rectangle.
    cairo_new_path($cr);
    cairo_rectangle($cr, -10, -10, 20, 20);
    expect(cairo_in_fill($cr, 0, 0))->toBeTrue();

    // Simple circle.
    cairo_new_path($cr);
    cairo_arc($cr, 0, 0, 10, 0, 2 * M_PI);
    expect(cairo_in_fill($cr, 0, 0))->toBeTrue();

    // Overlapping circle and rectangle.
    cairo_new_path($cr);
    cairo_rectangle($cr, -10, -10, 20, 20);
    cairo_new_sub_path($cr);
    cairo_arc($cr, 0, 0, 10, 0, 2 * M_PI);
    expect(cairo_in_fill($cr, 0, 0))->toBeTrue();

    // Holey rectangle.
    cairo_new_path($cr);
    cairo_rectangle($cr, -10, -10, 20, 20);
    cairo_rectangle($cr, 5, -5, -10, 10);
    expect(cairo_in_fill($cr, 0, 0))->toBeFalse();

    // Holey circle.
    cairo_new_path($cr);
    cairo_arc($cr, 0, 0, 10, 0, 2 * M_PI);
    cairo_arc_negative($cr, 0, 0, 5, 0, -2 * M_PI);
    expect(cairo_in_fill($cr, 0, 0))->toBeFalse();

    // Not a holey circle.
    cairo_new_path($cr);
    cairo_arc($cr, 0, 0, 10, 0, 2 * M_PI);
    cairo_arc($cr, 0, 0, 5, 0, 2 * M_PI);
    expect(cairo_in_fill($cr, 0, 0))->toBeTrue();

    // Off-centre.
    cairo_new_path($cr);
    cairo_arc($cr, 7.5, 0, 10, 0, 2 * M_PI);
    cairo_arc_negative($cr, 7.5, 0, 5, 0, -2 * M_PI);
    expect(cairo_in_fill($cr, 7.5, 0))->toBeFalse();

    cairo_new_path($cr);
    cairo_arc($cr, 0, 7.5, 10, 0, 2 * M_PI);
    cairo_arc_negative($cr, 0, 7.5, 5, 0, -2 * M_PI);
    expect(cairo_in_fill($cr, 0, 7.5))->toBeFalse();

    cairo_new_path($cr);
    cairo_arc($cr, 15, 0, 10, 0, 2 * M_PI);
    expect(cairo_in_fill($cr, 15, 0))->toBeTrue();

    cairo_new_path($cr);
    cairo_arc($cr, 0, 15, 10, 0, 2 * M_PI);
    expect(cairo_in_fill($cr, 0, 15))->toBeTrue();

    // Simple rectangle away from the origin.
    cairo_new_path($cr);
    cairo_rectangle($cr, 10, 0, 5, 5);
    expect(cairo_in_fill($cr, 0, 0))->toBeFalse()
        ->and(cairo_in_fill($cr, 20, 20))->toBeFalse()
        ->and(cairo_in_fill($cr, 12.5, 2.5))->toBeTrue();

    // Off-centre triangle: outside, on an edge, inside.
    cairo_new_path($cr);
    cairo_move_to($cr, 10, 0);
    cairo_line_to($cr, 15, 5);
    cairo_line_to($cr, 5, 5);
    cairo_close_path($cr);
    foreach ([[0, 0], [5, 0], [15, 0], [20, 0], [0, 10], [10, 10], [20, 10], [7, 2.5], [13, 2.5]] as [$x, $y]) {
        expect(cairo_in_fill($cr, $x, $y))->toBeFalse();
    }
    foreach ([[7.5, 2.5], [12.5, 2.5], [10, 5], [8, 2.5], [12, 2.5]] as [$x, $y]) {
        expect(cairo_in_fill($cr, $x, $y))->toBeTrue();
    }

    cairo_destroy($cr);
});

// cairo's suite expects this one to fail (CAIRO_TEST_XFAILURE when any point counts as inside): in_fill gives
// false positives where the tessellator makes empty trapezoids and a point lands on their edge.
it('finds points on the edges of empty trapezoids inside, as cairo\'s suite expects of it', function (): void {
    $cr = ct_context(10, 10);
    cairo_move_to($cr, 0, intdiv(10, 3));
    cairo_line_to($cr, 10, intdiv(10, 3));
    cairo_close_path($cr);
    cairo_move_to($cr, 0, 0);
    cairo_line_to($cr, 10, intdiv(10, 2));
    cairo_close_path($cr);
    cairo_move_to($cr, 0, intdiv(10, 2));
    cairo_line_to($cr, 10, 0);
    cairo_close_path($cr);
    expect(cairo_status($cr))->toBe(CAIRO_STATUS_SUCCESS);

    $inside = 0;
    for ($y = 0; $y < 10; $y++) {
        for ($x = 0; $x < 10; $x++) {
            $inside += cairo_in_fill($cr, $x, $y) ? 1 : 0;
        }
    }
    expect($inside)->toBeGreaterThan(0);

    cairo_destroy($cr);
});

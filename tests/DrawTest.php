<?php

declare(strict_types=1);

// Drawing tests from cairo's test/ directory, each draw() function ported line by line, run as cairo-test.c runs
// it on the image target (ARGB32) and compared with cairo's own reference image in tests/reference: equal once
// both images make the same PNG round trip. The tests ported are ones cairo's own runner, built from this cairo
// and pixman, matches to their reference exactly; a test cairo-test.c passes only through its perceptual diff,
// which reads every pixel, is not ported. The C arrays the tests draw from are memory ext-posi holds
// (ct_data_surface()).

/** @return array<string, array{int, int, Closure(cairo_t, int, int): void}> test name => [width, height, draw] */
function ct_drawings(): array
{
    return [
        // paint.c
        'paint' => [8, 8, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 0, 0, 1);
            cairo_paint($cr);
            cairo_translate($cr, 2, 2);
            cairo_scale($cr, 0.5, 0.5);
            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_paint($cr);
        }],

        // set-source.c
        'set-source' => [5, 5, static function (cairo_t $cr, int $width, int $height): void {
            $surface = ct_data_surface(pack('V', 0x8019334c), CAIRO_FORMAT_ARGB32, 1, 1, 4);
            $pattern = cairo_pattern_create_for_surface($surface);
            cairo_pattern_set_extend($pattern, CAIRO_EXTEND_REPEAT);
            for ($i = 0; $i < $width; $i++) {
                match ($i) {
                    0 => cairo_set_source_rgb($cr, .6, .7, .8),
                    1, 2 => cairo_set_source_rgba($cr, .2, .4, .6, 0.5),
                    default => cairo_set_source($cr, $pattern),
                };
                cairo_rectangle($cr, $i, 0, 1, $height);
                cairo_fill($cr);
            }
            cairo_pattern_destroy($pattern);
            cairo_surface_finish($surface);
            cairo_surface_destroy($surface);
        }],

        // fill-alpha.c
        'fill-alpha' => [2 * 60 + 4 * 2, 2 * 60 + 4 * 2, static function (cairo_t $cr, int $width, int $height): void {
            $size = 60;
            $pad = 2;
            $alpha = 1. / 3;
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);

            cairo_rectangle($cr, $pad, $pad, $size, $size);
            cairo_set_source_rgba($cr, 1, 0, 0, $alpha);
            cairo_fill($cr);

            cairo_translate($cr, $size + 2 * $pad, 0);
            cairo_arc($cr, $pad + $size / 2., $pad + $size / 2., $size / 2., 0, 2 * M_PI);
            cairo_set_source_rgba($cr, 0, 1, 0, $alpha);
            cairo_fill($cr);

            cairo_translate($cr, 0, $size + 2 * $pad);
            cairo_move_to($cr, $pad + intdiv($size, 2), $pad);
            cairo_line_to($cr, $pad + $size, $pad + $size);
            cairo_line_to($cr, $pad, $pad + $size);
            cairo_set_source_rgba($cr, 0, 0, 1, $alpha);
            cairo_fill($cr);

            cairo_translate($cr, -($size + 2 * $pad) + $size / 2., $size / 2.);
            for ($n = 0; $n < 5; $n++) {
                cairo_line_to($cr, intdiv($size, 2) * cos(2 * $n * 2 * M_PI / 10), intdiv($size, 2) * sin(2 * $n * 2 * M_PI / 10));
                cairo_line_to($cr, intdiv($size, 4) * cos((2 * $n + 1) * 2 * M_PI / 10), intdiv($size, 4) * sin((2 * $n + 1) * 2 * M_PI / 10));
            }
            cairo_set_source_rgba($cr, 0, 0, 0, $alpha);
            cairo_fill($cr);
        }],

        // zero-alpha.c
        'zero-alpha' => [3, 3, static function (cairo_t $cr, int $width, int $height): void {
            $reps = 10;
            cairo_set_source_rgb($cr, 1.0, 0.0, 0.0);
            cairo_paint($cr);

            cairo_set_source_rgba($cr, 0.0, 0.0, 0.0, 0.0);
            cairo_rectangle($cr, 1.0, 1.0, 1.0, 1.0);
            for ($i = 0; $i < $reps; $i++) {
                cairo_fill_preserve($cr);
            }
            cairo_new_path($cr);

            $surface = ct_data_surface(pack('V', 0), CAIRO_FORMAT_ARGB32, 1, 1, 4);
            cairo_set_source_surface($cr, $surface, 1, 1);
            for ($i = 0; $i < $reps; $i++) {
                cairo_paint($cr);
            }

            cairo_rectangle($cr, 1.0, 1.0, 1.0, 1.0);
            cairo_clip($cr);
            cairo_set_source_rgba($cr, 0.0, 0.0, 0.0, 0.0);
            for ($i = 0; $i < $reps; $i++) {
                cairo_paint($cr);
            }
            cairo_set_source_surface($cr, $surface, 1, 1);
            for ($i = 0; $i < $reps; $i++) {
                cairo_paint($cr);
            }
            cairo_surface_finish($surface);
            cairo_surface_destroy($surface);
        }],

        // implicit-close.c
        'implicit-close' => [40, 40, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);
            cairo_move_to($cr, 40, 0);
            cairo_rel_line_to($cr, 0, 40);
            cairo_rel_line_to($cr, -40, 0);
            cairo_set_source_rgb($cr, 0, 0, 0);
            cairo_fill_preserve($cr);
            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_stroke($cr);
        }],

        // fill-empty.c
        'fill-empty' => [10, 10, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 0, 0, 1);
            cairo_paint($cr);
            cairo_set_source_rgb($cr, 1, 0, 0);

            cairo_save($cr);
            cairo_rectangle($cr, 0, 0, 10, 5);
            cairo_clip($cr);
            cairo_fill($cr);
            cairo_restore($cr);

            cairo_save($cr);
            cairo_rectangle($cr, 0, 5, 10, 5);
            cairo_clip($cr);
            cairo_set_operator($cr, CAIRO_OPERATOR_DEST_IN);
            cairo_fill($cr);
            cairo_restore($cr);
        }],

        // fill-disjoint.c
        'fill-disjoint' => [300, 300, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 0, 0, 0);
            cairo_paint($cr);
            cairo_set_source_rgb($cr, 1, 1, 1);
            for ($x = 0; $x < 300 - 10; $x += 15) {
                cairo_rectangle($cr, $x, $x, 10, 300 - 2 * $x);
            }
            cairo_fill($cr);
        }],

        // curve-to-as-line-to.c
        'curve-to-as-line-to' => [30, 5, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1.0, 1.0, 1.0);
            cairo_paint($cr);
            cairo_set_line_width($cr, 1.0);
            cairo_set_line_cap($cr, CAIRO_LINE_CAP_BUTT);
            cairo_set_line_join($cr, CAIRO_LINE_JOIN_BEVEL);
            cairo_set_source_rgb($cr, 0.0, 0.0, 0.0);

            cairo_translate($cr, 0, 1.0);
            cairo_move_to($cr, 10.5, 0.5);
            cairo_curve_to($cr, 11.5, 0.5, -25.0, 0.5, 31.0, 0.5);
            cairo_stroke($cr);

            cairo_translate($cr, 0, 2.0);
            cairo_move_to($cr, 19.5, 0.5);
            cairo_curve_to($cr, 18.5, 0.5, 55.0, 0.5, -1.0, 0.5);
            cairo_stroke($cr);
        }],

        // arc-direction.c
        'arc-direction' => [2 * (3 * 2 + 2 * 40), 2 * (3 * 2 + 2 * 40), static function (cairo_t $cr, int $width, int $height): void {
            $size = 40;
            $pad = 2;
            $arcs = static function (cairo_t $cr) use ($size, $pad): void {
                $start = M_PI / 12;
                $stop = 2 * $start;
                $c = intdiv($size, 2);

                cairo_move_to($cr, $c, $c);
                cairo_arc($cr, $c, $c, $c, $start, $stop);
                cairo_fill($cr);

                cairo_translate($cr, $size + $pad, 0);
                cairo_move_to($cr, $c, $c);
                cairo_arc($cr, $c, $c, $c, 2 * M_PI - $stop, 2 * M_PI - $start);
                cairo_fill($cr);

                cairo_translate($cr, 0, $size + $pad);
                cairo_move_to($cr, $c, $c);
                cairo_arc_negative($cr, $c, $c, $c, 2 * M_PI - $stop, 2 * M_PI - $start);
                cairo_fill($cr);

                cairo_translate($cr, -$size - $pad, 0);
                cairo_move_to($cr, $c, $c);
                cairo_arc_negative($cr, $c, $c, $c, $start, $stop);
                cairo_fill($cr);
            };

            cairo_save($cr);
            cairo_set_source_rgb($cr, 1.0, 1.0, 1.0);
            cairo_paint($cr);
            cairo_restore($cr);

            cairo_save($cr);
            cairo_translate($cr, $pad, $pad);
            $arcs($cr);
            cairo_restore($cr);

            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_translate($cr, 2 * $size + 3 * $pad, 0);
            cairo_save($cr);
            cairo_translate($cr, 2 * $size + 2 * $pad, $pad);
            cairo_scale($cr, -1, 1);
            $arcs($cr);
            cairo_restore($cr);

            cairo_set_source_rgb($cr, 1, 0, 1);
            cairo_translate($cr, 0, 2 * $size + 3 * $pad);
            cairo_save($cr);
            cairo_translate($cr, 2 * $size + 2 * $pad, 2 * $size + 2 * $pad);
            cairo_scale($cr, -1, -1);
            $arcs($cr);
            cairo_restore($cr);

            cairo_set_source_rgb($cr, 0, 0, 1);
            cairo_translate($cr, -(2 * $size + 3 * $pad), 0);
            cairo_save($cr);
            cairo_translate($cr, $pad, 2 * $size + 2 * $pad);
            cairo_scale($cr, 1, -1);
            $arcs($cr);
            cairo_restore($cr);
        }],

        // degenerate-arc.c
        'degenerate-arc' => [40, 40, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);

            cairo_set_line_cap($cr, CAIRO_LINE_CAP_ROUND);
            cairo_set_line_width($cr, 5);
            cairo_set_source_rgb($cr, 0, 1, 0);
            for ($n = 0; $n < 8; $n++) {
                $theta = $n * 2 * M_PI / 8;
                cairo_new_sub_path($cr);
                cairo_arc($cr, 20, 20, 15, $theta, $theta);
                cairo_close_path($cr);
            }
            cairo_stroke($cr);

            cairo_set_line_width($cr, 2);
            cairo_set_source_rgb($cr, 0, 0, 1);
            for ($n = 0; $n < 8; $n++) {
                $theta = $n * 2 * M_PI / 8;
                cairo_move_to($cr, 20, 20);
                cairo_arc($cr, 20, 20, 15, $theta, $theta);
            }
            cairo_stroke($cr);

            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_arc($cr, 20, 20, 2, 0, 2 * M_PI);
            cairo_fill($cr);
        }],

        // path-append.c
        'path-append' => [600, 600, static function (cairo_t $cr, int $width, int $height): void {
            $xoffset = 50;
            $yoffset = 50;
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);

            cairo_translate($cr, 130, 130);
            cairo_rotate($cr, .5);
            cairo_rectangle($cr, 0, 0, 50, 100);
            $m = new cairo_matrix_t();
            cairo_get_matrix($cr, $m);

            $shadow = cairo_surface_create_similar(cairo_get_target($cr), CAIRO_CONTENT_COLOR_ALPHA, 600 - $xoffset, 600 - $yoffset);
            cairo_surface_set_device_offset($shadow, $xoffset, $yoffset);
            $shadowCr = cairo_create($shadow);
            cairo_surface_destroy($shadow);

            cairo_set_source_rgb($shadowCr, 0, 1, 0);
            cairo_set_matrix($shadowCr, $m);
            $path = cairo_copy_path($cr);
            cairo_new_path($shadowCr);
            cairo_append_path($shadowCr, $path);
            cairo_fill($shadowCr);
            cairo_path_destroy($path);

            cairo_identity_matrix($cr);
            cairo_translate($cr, 10, 50);
            cairo_set_source_surface($cr, cairo_get_target($shadowCr), 0, 0);
            cairo_paint($cr);
            cairo_set_matrix($cr, $m);
            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_fill($cr);

            cairo_destroy($shadowCr);
        }],

        // unaligned-box.c
        'unaligned-box' => [48, 52, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);
            cairo_set_source_rgb($cr, 0, 0, 0);
            cairo_translate($cr, 2, 2);
            for ($sx = 1; $sx <= 4; $sx++) {
                cairo_save($cr);
                for ($sy = 1; $sy <= 4; $sy++) {
                    cairo_rectangle($cr, 0, 0, $sx, $sy);
                    cairo_fill($cr);
                    cairo_rectangle($cr, $sx + 1 + .5, 0, $sx, $sy);
                    cairo_fill($cr);
                    cairo_rectangle($cr, 0, $sy + 1 + .5, $sx, $sy);
                    cairo_fill($cr);
                    cairo_rectangle($cr, $sx + 1 + .5, $sy + 1 + .5, $sx - .5, $sy - .5);
                    cairo_fill($cr);
                    cairo_translate($cr, 2 * $sx + 3, 0);
                }
                cairo_restore($cr);
                cairo_translate($cr, 0, 2 * $sy + 3);
            }
        }],

        // stroke-open-box.c
        'stroke-open-box' => [30, 32, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);
            cairo_set_source_rgb($cr, 0, 0, 0);
            cairo_move_to($cr, 5, 7);
            cairo_rel_line_to($cr, 20, 0);
            cairo_rel_line_to($cr, 0, 15);
            cairo_rel_line_to($cr, -20, 0);
            cairo_stroke($cr);
        }],

        // caps-joins-alpha.c
        'caps-joins-alpha' => [3 * (20 + 50) + 20, 20 + 50 + 20, static function (cairo_t $cr, int $width, int $height): void {
            $lw = 10.;
            $size = 5 * $lw;
            $pad = 2 * $lw;
            $path = static function (cairo_t $cr) use ($lw, $size): void {
                cairo_move_to($cr, 0., 0.);
                cairo_rel_line_to($cr, 0., $size);
                cairo_rel_line_to($cr, $size, 0.);
                cairo_close_path($cr);
                cairo_move_to($cr, 2 * $lw, 0.);
                cairo_rel_line_to($cr, 3 * $lw, 0.);
                cairo_rel_line_to($cr, 0., 3 * $lw);
            };

            ct_paint_checkered($cr);
            cairo_set_line_width($cr, $lw);

            cairo_set_source_rgba($cr, 1.0, 0.0, 0.0, 0.5);
            cairo_translate($cr, $pad, $pad);
            $path($cr);
            cairo_set_line_cap($cr, CAIRO_LINE_CAP_BUTT);
            cairo_set_line_join($cr, CAIRO_LINE_JOIN_BEVEL);
            cairo_stroke($cr);

            cairo_set_source_rgba($cr, 0.0, 1.0, 0.0, 0.5);
            cairo_translate($cr, $size + $pad, 0.);
            $path($cr);
            cairo_set_line_cap($cr, CAIRO_LINE_CAP_ROUND);
            cairo_set_line_join($cr, CAIRO_LINE_JOIN_ROUND);
            cairo_stroke($cr);

            cairo_set_source_rgba($cr, 0.0, 0.0, 1.0, 0.5);
            cairo_translate($cr, $size + $pad, 0.);
            $path($cr);
            cairo_set_line_cap($cr, CAIRO_LINE_CAP_SQUARE);
            cairo_set_line_join($cr, CAIRO_LINE_JOIN_MITER);
            cairo_stroke($cr);
        }],

        // joins-star.c
        'joins-star' => [3 * (80 + 10) + 10, 2 * (80 + 10) + 10, static function (cairo_t $cr, int $width, int $height): void {
            ct_joins($cr, $height, static function (cairo_t $cr): void {
                $lw = 10.;
                $size = 8 * $lw;
                $p = 20;
                cairo_move_to($cr, $size / 2 - $p, $lw);
                cairo_line_to($cr, $size - $lw, $size / 2 + $p);
                cairo_line_to($cr, $size - $lw, $size / 2 - $p);
                cairo_line_to($cr, $size / 2 - $p, $size - $lw);
                cairo_line_to($cr, $size / 2 + $p, $size - $lw);
                cairo_line_to($cr, $lw, $size / 2 - $p);
                cairo_line_to($cr, $lw, $size / 2 + $p);
                cairo_line_to($cr, $size / 2 + $p, $lw);
                cairo_close_path($cr);
            });
        }],

        // joins-loop.c
        'joins-loop' => [3 * (80 + 10) + 10, 2 * (80 + 10) + 2 * 10, static function (cairo_t $cr, int $width, int $height): void {
            ct_joins($cr, $height, static function (cairo_t $cr): void {
                $size = 80.;
                cairo_move_to($cr, 0, 0);
                cairo_rel_curve_to($cr, $size, 0, 0, $size, $size, $size);
                cairo_rel_line_to($cr, -$size, 0);
                cairo_rel_curve_to($cr, $size, 0, 0, -$size, $size, -$size);
                cairo_close_path($cr);
            });
        }],

        // dash-offset-negative.c
        'dash-offset-negative' => [19, 19, static function (cairo_t $cr, int $width, int $height): void {
            $dashes = [1];
            cairo_save($cr);
            cairo_set_source_rgb($cr, 1.0, 1.0, 1.0);
            cairo_paint($cr);
            cairo_restore($cr);

            cairo_set_line_width($cr, 2);

            cairo_set_dash($cr, $dashes, 1, 0.);
            cairo_move_to($cr, 1, 2);
            cairo_line_to($cr, 18, 2);
            cairo_stroke($cr);
            cairo_move_to($cr, 1.5, 5);
            cairo_line_to($cr, 18., 5);
            cairo_stroke($cr);

            cairo_set_dash($cr, $dashes, 1, 0.5);
            cairo_move_to($cr, 1, 8);
            cairo_line_to($cr, 18, 8);
            cairo_stroke($cr);

            cairo_set_dash($cr, $dashes, 1, -4);
            cairo_move_to($cr, 1, 11);
            cairo_line_to($cr, 18, 11);
            cairo_stroke($cr);
            cairo_move_to($cr, 1.5, 14);
            cairo_line_to($cr, 18., 14);
            cairo_stroke($cr);

            cairo_set_dash($cr, $dashes, 1, -3.5);
            cairo_move_to($cr, 1, 17);
            cairo_line_to($cr, 18, 17);
            cairo_stroke($cr);
        }],

        // degenerate-dash.c
        'degenerate-dash' => [210 + 2 * 5, 210 + 2 * 5, static function (cairo_t $cr, int $width, int $height): void {
            $pad = 5;
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);
            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_set_dash($cr, [25, 25], 2, 0.);
            cairo_set_line_width($cr, 10);
            cairo_translate($cr, 5 + $pad, 5 + $pad);
            foreach ([CAIRO_LINE_JOIN_ROUND, CAIRO_LINE_JOIN_MITER, CAIRO_LINE_JOIN_BEVEL] as $join) {
                cairo_set_line_join($cr, $join);
                cairo_save($cr);
                foreach ([CAIRO_LINE_CAP_ROUND, CAIRO_LINE_CAP_SQUARE, CAIRO_LINE_CAP_BUTT] as $cap) {
                    cairo_set_line_cap($cr, $cap);
                    cairo_move_to($cr, 0, 0);
                    cairo_line_to($cr, 50, 0);
                    cairo_line_to($cr, 50, 50);
                    cairo_stroke($cr);
                    cairo_translate($cr, 75, 0);
                }
                cairo_restore($cr);
                cairo_translate($cr, 0, 75);
            }
        }],

        // overlapping-dash-caps.c
        'overlapping-dash-caps' => [100, 100, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);
            cairo_set_line_width($cr, 15);

            cairo_set_dash($cr, [20, 10], 2, 0);
            cairo_new_sub_path($cr);
            cairo_arc($cr, 50, 50, 50 - 10, 0, 2 * M_PI);
            cairo_set_source_rgba($cr, 1, 0, 0, 0.5);
            cairo_set_line_cap($cr, CAIRO_LINE_CAP_ROUND);
            cairo_stroke($cr);

            cairo_set_dash($cr, [10, 1], 2, 0);
            cairo_new_sub_path($cr);
            cairo_arc($cr, 50, 50, 25 - 5, 0, 2 * M_PI);
            cairo_set_line_cap($cr, CAIRO_LINE_CAP_SQUARE);
            cairo_set_source_rgba($cr, 0, 1, 0, 0.5);
            cairo_stroke($cr);
        }],

        // miter-precision.c
        'miter-precision' => [120, 100, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);
            cairo_set_source_rgb($cr, 0, 0, 0);
            cairo_set_miter_limit($cr, 100000);
            for ($xscale = 1.0; $xscale <= 1000; $xscale += 999) {
                for ($yscale = 1.0; $yscale <= 1000; $yscale += 999) {
                    $max = max($xscale, $yscale);
                    cairo_save($cr);
                    if ($xscale > 1) {
                        cairo_translate($cr, 50, 0);
                    }
                    if ($yscale > 1) {
                        cairo_translate($cr, 0, 50);
                    }
                    cairo_scale($cr, $xscale, $yscale);
                    cairo_set_line_width($cr, 10.0 / $max);
                    cairo_move_to($cr, 10.0 / $xscale, 10.0 / $yscale);
                    cairo_line_to($cr, 40.0 / $xscale, 10.0 / $yscale);
                    cairo_line_to($cr, 10.0 / $xscale, 30.0 / $yscale);
                    cairo_stroke($cr);
                    cairo_restore($cr);
                }
            }
        }],

        // rotate-stroke-box.c
        'rotate-stroke-box' => [30, 30, static function (cairo_t $cr, int $width, int $height): void {
            cairo_save($cr);
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);
            cairo_restore($cr);
            cairo_rectangle($cr, 5, 5, 20, 20);
            cairo_rotate($cr, M_PI / 4);
            cairo_stroke($cr);
        }],

        // stroke-pattern.c
        'stroke-pattern' => [80, 80, static function (cairo_t $cr, int $width, int $height): void {
            ct_paint_checkered($cr);
            cairo_scale($cr, 0.3, 0.3);
            cairo_translate($cr, 50, 50);
            $pattern = cairo_pattern_create_linear(70, 100, 130, 100);
            cairo_pattern_add_color_stop_rgba($pattern, 0, 1, 0, 0, 1.0);
            cairo_pattern_add_color_stop_rgba($pattern, 1, 0, 1, 0, 0.5);
            cairo_pattern_set_extend($pattern, CAIRO_EXTEND_PAD);
            cairo_set_source($cr, $pattern);
            cairo_move_to($cr, 20, 20);
            cairo_curve_to($cr, 130, 0, 70, 200, 180, 180);
            cairo_set_line_width($cr, 20);
            cairo_stroke($cr);
            cairo_pattern_destroy($pattern);
        }],

        // clip-fill.c
        'clip-fill' => [2 * 20, 20, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);

            cairo_save($cr);
            cairo_set_fill_rule($cr, CAIRO_FILL_RULE_EVEN_ODD);
            cairo_rectangle($cr, 0, 0, 20, 20);
            cairo_rectangle($cr, 3, 3, 10, 10);
            cairo_rectangle($cr, 7, 7, 10, 10);
            cairo_clip($cr);
            cairo_set_source_rgb($cr, 0.7, 0, 0);
            cairo_paint($cr);
            cairo_set_source_rgb($cr, 0, 0.7, 0);
            cairo_arc($cr, 10, 10, 8, 0, 2 * M_PI);
            cairo_fill($cr);
            cairo_restore($cr);

            cairo_translate($cr, 20, 0);
            cairo_save($cr);
            cairo_arc($cr, 10, 10, 10, 0, 2 * M_PI);
            cairo_new_sub_path($cr);
            cairo_arc_negative($cr, 10, 10, 5, 2 * M_PI, 0);
            cairo_new_sub_path($cr);
            cairo_arc($cr, 10, 10, 2, 0, 2 * M_PI);
            cairo_clip($cr);
            cairo_set_source_rgb($cr, 0, 0, 0.7);
            cairo_paint($cr);
            cairo_set_source_rgb($cr, 0, 0.7, 0);
            cairo_arc($cr, 10, 10, 7.5, 0, 2 * M_PI);
            cairo_fill($cr);
            cairo_restore($cr);
        }],

        // clip-twice.c
        'clip-twice' => [64, 64, static function (cairo_t $cr, int $width, int $height): void {
            $w = 64;
            $h = 64;
            cairo_new_path($cr);
            cairo_arc($cr, intdiv($w, 2), intdiv($h, 2), intdiv($w, 3), 0, 2 * M_PI);
            cairo_clip($cr);

            cairo_new_path($cr);
            cairo_move_to($cr, 0, 0);
            cairo_line_to($cr, intdiv($w, 4), intdiv($h, 2));
            cairo_line_to($cr, 0, $h);
            cairo_line_to($cr, $w, $h);
            cairo_line_to($cr, intdiv(3 * $w, 4), intdiv($h, 2));
            cairo_line_to($cr, $w, 0);
            cairo_close_path($cr);
            cairo_clip($cr);

            cairo_set_source_rgb($cr, 0, 0, 0.6);
            cairo_new_path($cr);
            cairo_move_to($cr, 0, 0);
            cairo_line_to($cr, 0, $h);
            cairo_line_to($cr, intdiv($w, 2), intdiv(3 * $h, 4));
            cairo_line_to($cr, $w, $h);
            cairo_line_to($cr, $w, 0);
            cairo_line_to($cr, intdiv($w, 2), intdiv($h, 4));
            cairo_close_path($cr);
            cairo_fill($cr);

            cairo_new_path($cr);
            cairo_arc($cr, intdiv($w, 2), intdiv($h, 2), intdiv($w, 5), 0, 2 * M_PI);
            cairo_clip($cr);
            cairo_set_source_rgb($cr, 1, 1, 0);
            cairo_paint($cr);
        }],

        // clip-nesting.c
        'clip-nesting' => [100, 100, static function (cairo_t $cr, int $width, int $height): void {
            $size = 100;
            $border = 10;
            $lw = 20;
            $propagate = static function (cairo_t $dst, cairo_t $src): void {
                $status = cairo_status($src);
                if ($status !== CAIRO_STATUS_SUCCESS) {
                    cairo_append_path($dst, new cairo_path_t($status, [], 0));
                }
            };

            $target = cairo_get_group_target($cr);
            $cr2 = cairo_create($target);
            cairo_move_to($cr2, $border, $border);
            cairo_line_to($cr2, $border + $lw, $border);
            cairo_line_to($cr2, $size - $border, $size - $border);
            cairo_line_to($cr2, $size - $border - $lw, $size - $border);
            cairo_clip($cr2);
            cairo_set_source_rgb($cr2, 0, 0, 1);
            cairo_paint($cr2);
            cairo_set_source_rgb($cr2, 1, 1, 1);
            cairo_rectangle($cr2, intdiv($size, 2) - intdiv($lw, 2), $border, $lw, $size - 2 * $border);
            cairo_fill($cr2);

            $cr3 = cairo_create($target);
            cairo_set_source_rgb($cr3, 1, 1, 1);
            cairo_rectangle($cr3, $size - $border - $lw, $border, $lw, $size - 2 * $border);
            cairo_fill($cr3);

            $propagate($cr, $cr3);
            cairo_destroy($cr3);
            $propagate($cr, $cr2);
            cairo_destroy($cr2);

            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_rectangle($cr, $border, $border, $lw, $size - 2 * $border);
            cairo_fill($cr);
        }],

        // clip-intersect.c
        'clip-intersect' => [20, 20, static function (cairo_t $cr, int $width, int $height): void {
            $mask = static function (cairo_t $cr): void {
                cairo_move_to($cr, 10, 0);
                cairo_line_to($cr, 0, 10);
                cairo_line_to($cr, 10, 20);
                cairo_line_to($cr, 20, 10);
                cairo_clip($cr);
            };

            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);

            $mask($cr);
            cairo_set_source_rgb($cr, 0, 1, 0);
            cairo_paint($cr);
            cairo_reset_clip($cr);

            cairo_set_source_rgb($cr, 1, 0, 0);
            foreach ([[0, 0, 4, 4], [20, 0, -4, 4], [20, 20, -4, -4], [0, 20, 4, -4]] as [$x, $y, $w, $h]) {
                cairo_rectangle($cr, $x, $y, $w, $h);
                cairo_clip($cr);
                $mask($cr);
                cairo_paint($cr);
                cairo_reset_clip($cr);
            }

            cairo_set_source_rgb($cr, 0, 0, 1);
            cairo_rectangle($cr, 8, 8, 4, 4);
            cairo_clip($cr);
            $mask($cr);
            cairo_paint($cr);
            cairo_reset_clip($cr);
        }],

        // clip-unbounded.c
        'clip-unbounded' => [10, 10, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 0, 0, 1);
            cairo_paint($cr);

            cairo_rectangle($cr, 0, 0, 5, 10);
            cairo_clip($cr);

            $similar = cairo_surface_create_similar(cairo_get_target($cr), CAIRO_CONTENT_COLOR, 5, 10);
            $c = cairo_create($similar);
            cairo_surface_destroy($similar);
            cairo_set_source_rgb($c, 1, 0, 0);
            cairo_paint($c);
            $source = cairo_surface_reference(cairo_get_target($c));
            cairo_destroy($c);

            cairo_set_source_surface($cr, $source, 5, 0);
            cairo_surface_destroy($source);
            cairo_set_operator($cr, CAIRO_OPERATOR_SOURCE);
            cairo_paint($cr);
        }],

        // inverted-clip.c
        'inverted-clip' => [100, 100, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_fill_rule($cr, CAIRO_FILL_RULE_EVEN_ODD);
            cairo_set_source_rgb($cr, 0, 1, 0);
            cairo_arc($cr, 50, 50, 40, 0, 2 * M_PI);
            cairo_clip_preserve($cr);
            cairo_paint($cr);
            cairo_rectangle($cr, 0, 0, 100, 100);
            cairo_reset_clip($cr);
            cairo_clip($cr);
            cairo_paint($cr);
        }],

        // clip-disjoint.c
        'clip-disjoint' => [300, 300, static function (cairo_t $cr, int $width, int $height): void {
            $curve = static function (cairo_t $cr): void {
                cairo_set_line_width($cr, 2);
                cairo_move_to($cr, 100, 320);
                cairo_curve_to($cr, 110, -80, 180, 60, 300, 170);
                cairo_set_line_width($cr, 5);
                cairo_stroke($cr);
            };

            cairo_set_source_rgba($cr, 0.8, 0.8, 1.9, 1.0);
            cairo_paint($cr);
            cairo_set_source_rgba($cr, 0.6, 0.8, 0.6, 1.0);
            $curve($cr);

            cairo_rectangle($cr, 228, 131, 50, 13);
            cairo_rectangle($cr, 20, 99, 200, 75);
            cairo_clip_preserve($cr);
            cairo_set_source_rgba($cr, 1.0, 0.5, 0.5, 0.8);
            cairo_fill($cr);

            cairo_set_source_rgba($cr, 0, 0, 1.0, 1.0);
            $curve($cr);
        }],

        // clip-empty-group.c
        'clip-empty-group' => [40, 40, static function (cairo_t $cr, int $width, int $height): void {
            cairo_paint($cr);
            cairo_rectangle($cr, 20, 20, 0, 0);
            cairo_clip($cr);

            cairo_push_group($cr);
            cairo_reset_clip($cr);
            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_paint($cr);
            cairo_rectangle($cr, 0, 0, $width, $height);
            cairo_set_source_rgba($cr, 0, 1, 0, .5);
            cairo_fill($cr);
            cairo_move_to($cr, 0, 20);
            cairo_line_to($cr, $width, 20);
            cairo_set_source_rgb($cr, 0, 0, 1);
            cairo_stroke($cr);
            cairo_pop_group_to_source($cr);

            cairo_reset_clip($cr);
            cairo_paint($cr);
        }],

        // linear-gradient.c
        'linear-gradient' => [3 * 6 + 4 * 1, 2 * 3 * 6 + (2 * 3 + 1) * 1, static function (cairo_t $cr, int $width, int $height): void {
            $unit = 6;
            $pad = 1;
            $angles = [0, 45, 90];
            $rotations = [0, 45, 90];
            $stops = [2, 3];
            cairo_set_source_rgb($cr, 0.5, 0.5, 0.5);
            cairo_paint($cr);
            foreach ($angles as $i => $gradientAngle) {
                foreach ($rotations as $j => $rotateAngle) {
                    foreach ($stops as $k => $nStops) {
                        cairo_save($cr);
                        cairo_translate($cr, $pad + ($pad + $unit) * $i, $pad + ($pad + $unit) * (3 * $k + $j));
                        cairo_scale($cr, $unit, $unit);

                        $g = $gradientAngle * M_PI / 180.;
                        cairo_rectangle($cr, 0, 0, 1, 1);
                        cairo_clip($cr);
                        cairo_new_path($cr);
                        cairo_set_source_rgb($cr, 0.0, 0.0, 0.0);
                        cairo_rectangle($cr, 0, 0, 1, 1);
                        cairo_fill($cr);
                        cairo_translate($cr, 0.5, 0.5);
                        cairo_scale($cr, 1 / 1.5, 1 / 1.5);
                        cairo_rotate($cr, $rotateAngle * M_PI / 180.);
                        $pattern = cairo_pattern_create_linear(-0.5 * cos($g), -0.5 * sin($g), 0.5 * cos($g), 0.5 * sin($g));
                        if ($nStops === 2) {
                            cairo_pattern_add_color_stop_rgb($pattern, 0., 0.3, 0.3, 0.3);
                            cairo_pattern_add_color_stop_rgb($pattern, 1., 1.0, 1.0, 1.0);
                        } else {
                            cairo_pattern_add_color_stop_rgb($pattern, 0., 1.0, 0.0, 0.0);
                            cairo_pattern_add_color_stop_rgb($pattern, 0.5, 1.0, 1.0, 1.0);
                            cairo_pattern_add_color_stop_rgb($pattern, 1., 0.0, 0.0, 1.0);
                        }
                        cairo_set_source($cr, $pattern);
                        cairo_pattern_destroy($pattern);
                        cairo_rectangle($cr, -0.5, -0.5, 1, 1);
                        cairo_fill($cr);

                        cairo_restore($cr);
                    }
                }
            }
        }],

        // linear-gradient-one-stop.c
        'linear-gradient-one-stop' => [(16 + 3) * 4 + 3, 3 * (16 + 3) + 3, static function (cairo_t $cr, int $width, int $height): void {
            $size = 16;
            $pad = 3;
            cairo_set_operator($cr, CAIRO_OPERATOR_SOURCE);
            cairo_translate($cr, $pad, $pad);
            for ($i = 0; $i < 3; $i++) {
                cairo_save($cr);
                foreach ([CAIRO_EXTEND_NONE, CAIRO_EXTEND_REPEAT, CAIRO_EXTEND_REFLECT, CAIRO_EXTEND_PAD] as $extend) {
                    cairo_reset_clip($cr);
                    cairo_rectangle($cr, 0, 0, $size, $size);
                    cairo_clip($cr);
                    $pattern = match ($i) {
                        0 => cairo_pattern_create_linear(0, 2 * $pad, 0, $size - 2 * $pad),
                        1 => cairo_pattern_create_linear(2 * $pad, 2 * $pad, $size - 2 * $pad, $size - 2 * $pad),
                        2 => cairo_pattern_create_linear(2 * $pad, 0, $size - 2 * $pad, 0),
                    };
                    cairo_pattern_add_color_stop_rgb($pattern, 0.25, 0, 0, 1);
                    cairo_pattern_set_extend($pattern, $extend);
                    cairo_set_source($cr, $pattern);
                    cairo_paint($cr);
                    cairo_pattern_destroy($pattern);
                    cairo_translate($cr, $size + $pad, 0);
                }
                cairo_restore($cr);
                cairo_translate($cr, 0, $size + $pad);
            }
        }],

        // gradient-zero-stops.c
        'gradient-zero-stops' => [2, 2, static function (cairo_t $cr, int $width, int $height): void {
            $pattern = cairo_pattern_create_linear(0., 0., 1., 1.);
            cairo_set_source($cr, $pattern);
            cairo_paint($cr);
            cairo_pattern_destroy($pattern);

            $pattern = cairo_pattern_create_radial(0., 0., 0., 1., 1., 1.);
            cairo_set_source($cr, $pattern);
            cairo_paint($cr);
            cairo_pattern_destroy($pattern);
        }],

        // linear-uniform.c
        'linear-uniform' => [40, 40, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 0, 0, 0);
            cairo_paint($cr);

            $pattern = cairo_pattern_create_linear(0, 0, 0, $height);
            cairo_pattern_add_color_stop_rgba($pattern, 0, 1, 1, 1, .5);
            cairo_pattern_add_color_stop_rgba($pattern, 1, 1, 1, 1, .5);
            cairo_set_source($cr, $pattern);
            cairo_pattern_destroy($pattern);
            cairo_rectangle($cr, 0, 0, intdiv($width, 2), $height);
            cairo_fill($cr);

            $pattern = cairo_pattern_create_linear(0, 0, 0, $height);
            cairo_pattern_add_color_stop_rgb($pattern, 0, 1, 1, 1);
            cairo_pattern_add_color_stop_rgb($pattern, 1, 1, 1, 1);
            cairo_set_source($cr, $pattern);
            cairo_pattern_destroy($pattern);
            cairo_rectangle($cr, intdiv($width, 2), 0, intdiv($width, 2), $height);
            cairo_fill($cr);
        }],

        // huge-linear.c
        'huge-linear' => [600, 350, static function (cairo_t $cr, int $width, int $height): void {
            $factor = 1.e6;
            $matrix = new cairo_matrix_t(0, -4.5254285714285709 * $factor, -2.6398333333333333 * $factor, 0, 0, 0);
            $pattern = cairo_pattern_create_linear(-16384 * $factor, 0, 16384 * $factor, 0);
            cairo_pattern_add_color_stop_rgba($pattern, 0, 0.376471, 0.533333, 0.27451, 1);
            cairo_pattern_add_color_stop_rgba($pattern, 1, 1, 1, 1, 1);
            cairo_pattern_set_matrix($pattern, $matrix);

            cairo_scale($cr, 0.05, 0.05);
            cairo_translate($cr, 6000, 3500);
            cairo_set_source($cr, $pattern);
            cairo_rectangle($cr, -6000, -3500, 12000, 7000);
            cairo_pattern_destroy($pattern);
            cairo_fill($cr);
        }],

        // mesh-pattern-accuracy.c
        'mesh-pattern-accuracy' => [256, 256, static function (cairo_t $cr, int $width, int $height): void {
            ct_paint_checkered($cr);
            $pattern = cairo_pattern_create_mesh();

            cairo_mesh_pattern_begin_patch($pattern);
            cairo_mesh_pattern_move_to($pattern, 0, 0);
            cairo_mesh_pattern_line_to($pattern, 1, 0);
            cairo_mesh_pattern_line_to($pattern, 1, 1);
            cairo_mesh_pattern_line_to($pattern, 0, 1);
            cairo_mesh_pattern_set_corner_color_rgb($pattern, 0, 0, 0, 0);
            cairo_mesh_pattern_set_corner_color_rgb($pattern, 1, 1, 1, 1);
            cairo_mesh_pattern_set_corner_color_rgb($pattern, 2, 0, 0, 0);
            cairo_mesh_pattern_set_corner_color_rgb($pattern, 3, 1, 1, 1);
            cairo_mesh_pattern_end_patch($pattern);

            cairo_mesh_pattern_begin_patch($pattern);
            $offset = 0.5 / 256;
            cairo_mesh_pattern_move_to($pattern, 0.5 + $offset, 0.5 + $offset);
            cairo_mesh_pattern_line_to($pattern, 0.5 + $offset, 0.5 - $offset);
            cairo_mesh_pattern_line_to($pattern, 0.5 - $offset, 0.5 - $offset);
            cairo_mesh_pattern_line_to($pattern, 0.5 - $offset, 0.5 + $offset);
            for ($corner = 0; $corner < 4; $corner++) {
                cairo_mesh_pattern_set_corner_color_rgb($pattern, $corner, 1, 0, 0);
            }
            cairo_mesh_pattern_end_patch($pattern);

            cairo_scale($cr, 256, 256);
            cairo_set_source($cr, $pattern);
            cairo_paint($cr);
            cairo_pattern_destroy($pattern);
        }],

        // operator.c
        'operator' => [(10 + 3) * (CAIRO_OPERATOR_SATURATE + 1) + 3, 10 + 2 * 3, static function (cairo_t $cr, int $width, int $height): void {
            ct_operators($cr, static fn (cairo_t $cr) => cairo_set_source_rgb($cr, 0, 0, 1));
        }],

        // operator-alpha.c
        'operator-alpha' => [(10 + 3) * (CAIRO_OPERATOR_SATURATE + 1) + 3, 10 + 2 * 3, static function (cairo_t $cr, int $width, int $height): void {
            ct_operators($cr, static fn (cairo_t $cr) => cairo_set_source_rgba($cr, 0, 0, 1, .33));
        }],

        // over-between-source.c
        'over-between-source' => [2 + 40 + 2, 2 + 40 + 2, static function (cairo_t $cr, int $width, int $height): void {
            cairo_translate($cr, 2, 2);

            cairo_move_to($cr, 8, 8);
            cairo_rel_line_to($cr, 20, 0);
            cairo_rel_line_to($cr, -20, 20);
            cairo_close_path($cr);
            cairo_set_operator($cr, CAIRO_OPERATOR_SOURCE);
            cairo_set_source_rgba($cr, 1., 0., 0., 0.5);
            cairo_fill($cr);

            cairo_arc($cr, 20, 20, 10, 0., 2. * M_PI);
            cairo_set_operator($cr, CAIRO_OPERATOR_OVER);
            cairo_set_source_rgba($cr, 0., 1., 0., 0.5);
            cairo_fill($cr);

            cairo_move_to($cr, 20, 20);
            cairo_rel_line_to($cr, 20, 0);
            cairo_rel_line_to($cr, -20, 20);
            cairo_close_path($cr);
            cairo_set_operator($cr, CAIRO_OPERATOR_SOURCE);
            cairo_set_source_rgba($cr, 1., 0., 0., 0.5);
            cairo_fill($cr);
        }],

        // paint-repeat.c
        'paint-repeat' => [8, 8, static function (cairo_t $cr, int $width, int $height): void {
            $surface = ct_data_surface(ct_quad_pixels(), CAIRO_FORMAT_RGB24, 4, 4, 16);
            cairo_set_source_surface($cr, $surface, 10, 10);
            cairo_pattern_set_filter(cairo_get_source($cr), CAIRO_FILTER_NEAREST);
            cairo_pattern_set_extend(cairo_get_source($cr), CAIRO_EXTEND_REPEAT);
            cairo_paint($cr);
            cairo_surface_finish($surface);
            cairo_surface_destroy($surface);
        }],

        // extend-pad.c
        'extend-pad' => [90, 90, static function (cairo_t $cr, int $width, int $height): void {
            $surface = cairo_image_surface_create(CAIRO_FORMAT_RGB24, 2, 2);
            $c = cairo_create($surface);
            cairo_surface_destroy($surface);
            foreach ([[1, 1, 1, 0, 0], [1, 0, 0, 1, 0], [0, 1, 0, 0, 1], [0, 0, 1, 1, 1]] as [$r, $g, $b, $x, $y]) {
                cairo_set_source_rgb($c, $r, $g, $b);
                cairo_rectangle($c, $x, $y, 1, 1);
                cairo_fill($c);
            }
            cairo_set_source_surface($cr, cairo_get_target($c), intdiv($width, 2) - 1, intdiv($height, 2) - 1);
            cairo_destroy($c);
            cairo_pattern_set_extend(cairo_get_source($cr), CAIRO_EXTEND_PAD);
            cairo_paint($cr);
        }],

        // filter-nearest-offset.c
        'filter-nearest-offset' => [1 + 10 * (4 + 1) + 1, 1 + 10 * (4 + 1) + 1, static function (cairo_t $cr, int $width, int $height): void {
            $stamp = 4;
            $pad = 1;
            $steps = 10;
            cairo_save($cr);
            cairo_set_source_rgb($cr, .7, .7, .7);
            cairo_paint($cr);
            cairo_restore($cr);

            cairo_move_to($cr, $pad + intdiv($steps, 2) * ($stamp + $pad), 0);
            cairo_rel_line_to($cr, 0, $height);
            cairo_move_to($cr, 0, $pad + intdiv($steps, 2) * ($stamp + $pad));
            cairo_rel_line_to($cr, $width, 0);
            cairo_set_line_width($cr, 2.0);
            cairo_stroke($cr);

            $surface = ct_data_surface(ct_quad_pixels(), CAIRO_FORMAT_RGB24, $stamp, $stamp, $stamp * 4);
            for ($j = 0; $j < $steps; $j++) {
                for ($i = 0; $i < $steps; $i++) {
                    cairo_save($cr);
                    cairo_set_source_surface($cr, $surface, $pad + $i * ($stamp + $pad) + $i * 1.0 / $steps, $pad + $j * ($stamp + $pad) + $j * 1.0 / $steps);
                    cairo_pattern_set_filter(cairo_get_source($cr), CAIRO_FILTER_NEAREST);
                    cairo_paint($cr);
                    cairo_restore($cr);
                }
            }
            cairo_surface_finish($surface);
            cairo_surface_destroy($surface);
        }],

        // subsurface-repeat.c
        'subsurface-repeat' => [60, 60, static function (cairo_t $cr, int $width, int $height): void {
            ct_subsurface_quad($cr, $width, $height, CAIRO_EXTEND_REPEAT);
        }],

        // subsurface-pad.c
        'subsurface-pad' => [60, 60, static function (cairo_t $cr, int $width, int $height): void {
            ct_subsurface_quad($cr, $width, $height, CAIRO_EXTEND_PAD);
        }],

        // push-group.c
        'push-group' => [(100 + 5) + 5, (100 + 5) + 5, static function (cairo_t $cr, int $width, int $height): void {
            $unit = 100;
            $pad = 5;
            $inner = 10;
            $gradient = cairo_pattern_create_linear($unit - $inner * 2, 0, $unit - $inner * 2, $unit - $inner * 2);
            cairo_pattern_add_color_stop_rgba($gradient, 0.0, 0.3, 0.3, 0.3, 1.0);
            cairo_pattern_add_color_stop_rgba($gradient, 1.0, 1.0, 1.0, 1.0, 1.0);

            cairo_save($cr);
            cairo_translate($cr, $pad, $pad);

            cairo_save($cr);
            cairo_translate($cr, $inner, $inner);
            cairo_new_path($cr);
            cairo_rectangle($cr, 0, 0, $unit - $inner * 2, $unit - $inner * 2);
            cairo_set_source($cr, $gradient);
            cairo_fill($cr);
            cairo_restore($cr);

            cairo_rectangle($cr, 0, 0, $unit, $unit);
            cairo_clip($cr);
            cairo_rectangle($cr, 0, 0, $unit, $unit);
            cairo_set_source_rgba($cr, 0, 0, 0, 1);
            cairo_set_line_width($cr, 2);
            cairo_stroke($cr);

            cairo_push_group($cr);
            cairo_move_to($cr, intdiv($unit, 2), 0);
            cairo_line_to($cr, $unit, intdiv($unit, 2));
            cairo_line_to($cr, intdiv($unit, 2), $unit);
            cairo_line_to($cr, 0, intdiv($unit, 2));
            cairo_close_path($cr);
            cairo_set_source_rgba($cr, 0, 0, 1, 1);
            cairo_fill($cr);
            cairo_arc($cr, intdiv($unit, 2), intdiv($unit, 2), $unit / 3.5, 0, M_PI * 2);
            cairo_set_source_rgba($cr, 1, 0, 0, 1);
            cairo_fill($cr);
            cairo_pop_group_to_source($cr);
            cairo_paint_with_alpha($cr, 0.5);

            cairo_restore($cr);
            cairo_pattern_destroy($gradient);
        }],

        // group-paint.c
        'group-paint' => [10, 10, static function (cairo_t $cr, int $width, int $height): void {
            cairo_push_group($cr);
            cairo_set_source_rgb($cr, 0, 0, 1);
            cairo_paint($cr);
            cairo_pop_group_to_source($cr);
            cairo_set_operator($cr, CAIRO_OPERATOR_SOURCE);
            cairo_paint($cr);
        }],

        // mask-alpha.c
        'mask-alpha' => [2 + 40 + 2, 2 + 40 + 2, static function (cairo_t $cr, int $width, int $height): void {
            $size = 40;
            cairo_translate($cr, 2, 2);

            cairo_push_group($cr);
            cairo_set_source_rgba($cr, 0.8, 0.8, 0.8, 0.4);
            cairo_paint($cr);
            cairo_arc($cr, intdiv($size, 2), intdiv($size, 2), intdiv($size, 6), 0., 2. * M_PI);
            cairo_set_source_rgba($cr, 0.4, 0.4, 0.4, 0.8);
            cairo_fill($cr);
            $pattern = cairo_pop_group($cr);

            cairo_push_group($cr);
            cairo_rectangle($cr, 0.3 * $size, 0.2 * $size, 0.5 * $size, 0.5 * $size);
            cairo_set_source_rgb($cr, 0, 0, 1);
            cairo_fill($cr);
            cairo_move_to($cr, 0.0, 0.8 * $size);
            cairo_rel_line_to($cr, 0.7 * $size, 0.0);
            cairo_rel_line_to($cr, -0.375 * $size, -0.6 * $size);
            cairo_close_path($cr);
            cairo_set_source_rgb($cr, 0, 1, 0);
            cairo_fill($cr);
            cairo_pop_group_to_source($cr);

            cairo_mask($cr, $pattern);
            cairo_pattern_destroy($pattern);
        }],

        // mask-ctm.c
        'mask-ctm' => [10, 10, static function (cairo_t $cr, int $width, int $height): void {
            $surface = ct_data_surface(pack('V*', 0x80000000, 0x80000000, 0x80000000, 0x80000000), CAIRO_FORMAT_ARGB32, 2, 2, 8);
            $mask = cairo_pattern_create_for_surface($surface);
            cairo_set_source_rgb($cr, 1.0, 0, 0);

            cairo_save($cr);
            cairo_translate($cr, 2, 2);
            cairo_mask($cr, $mask);
            cairo_restore($cr);

            $matrix = new cairo_matrix_t();
            cairo_matrix_init_translate($matrix, -4, -4);
            cairo_pattern_set_matrix($mask, $matrix);
            cairo_mask($cr, $mask);
            cairo_translate($cr, 2, 2);
            cairo_mask($cr, $mask);

            cairo_pattern_destroy($mask);
            cairo_surface_finish($surface);
            cairo_surface_destroy($surface);
        }],

        // smask-fill.c
        'smask-fill' => [60, 60, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 0, 0, 1.0);
            cairo_paint($cr);

            $mask = cairo_surface_create_similar(cairo_get_group_target($cr), CAIRO_CONTENT_ALPHA, $width, $height);
            $cr2 = cairo_create($mask);
            cairo_surface_destroy($mask);
            cairo_save($cr2);
            cairo_set_operator($cr2, CAIRO_OPERATOR_CLEAR);
            cairo_paint($cr2);
            cairo_restore($cr2);

            $pattern = cairo_pattern_create_linear(0, 0, $width, $height);
            cairo_pattern_add_color_stop_rgba($pattern, 0.00, 0., 0., 0., 0.);
            cairo_pattern_add_color_stop_rgba($pattern, 0.25, 1., 1., 1., 1.);
            cairo_pattern_add_color_stop_rgba($pattern, 0.50, 1., 1., 1., .5);
            cairo_pattern_add_color_stop_rgba($pattern, 0.75, 1., 1., 1., 1.);
            cairo_pattern_add_color_stop_rgba($pattern, 1.00, 0., 0., 0., 0.);
            cairo_set_source($cr2, $pattern);
            cairo_pattern_destroy($pattern);
            cairo_arc($cr2, 0.5 * $width, 0.5 * $height, 0.45 * $height, 0, 2 * M_PI);
            cairo_fill($cr2);

            cairo_set_source_rgb($cr, 1.0, 0, 0);
            cairo_mask_surface($cr, cairo_get_target($cr2), 0, 0);
            cairo_destroy($cr2);
        }],

        // device-offset.c
        'device-offset' => [10, 10, static function (cairo_t $cr, int $width, int $height): void {
            $size = 10;
            $pad = 2;
            $square = static function (cairo_t $cr) use ($size, $pad): void {
                cairo_rectangle($cr, $pad, $pad, $size - 2 * $pad, $size - 2 * $pad);
                cairo_fill($cr);
            };

            cairo_set_source_rgb($cr, 0, 0, 1);
            $square($cr);

            $target = cairo_get_group_target($cr);
            $surface = cairo_surface_create_similar($target, cairo_surface_get_content($target), intdiv($size, 2), intdiv($size, 2));
            cairo_surface_set_device_offset($surface, -intdiv($size, 2), -intdiv($size, 2));
            $cr2 = cairo_create($surface);
            cairo_surface_destroy($surface);

            cairo_set_source_rgb($cr2, 1, 0, 0);
            $square($cr2);

            cairo_set_source_surface($cr, cairo_get_target($cr2), 0, 0);
            cairo_destroy($cr2);
            cairo_paint($cr);
        }],

        // device-offset-scale.c
        'device-offset-scale' => [20, 20, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 0, 0, 0);
            cairo_paint($cr);

            cairo_scale($cr, 0.5, 0.5);
            cairo_set_source_rgb($cr, 0, 0, 0.4);
            cairo_rectangle($cr, 6, 6, 10, 10);
            cairo_fill($cr);

            $second = cairo_image_surface_create(CAIRO_FORMAT_A8, 10, 10);
            cairo_surface_set_device_offset($second, -6, -6);
            $secondCr = cairo_create($second);
            cairo_surface_destroy($second);

            cairo_rectangle($secondCr, 6, 6, 10, 10);
            cairo_fill($secondCr);

            cairo_set_source_rgb($cr, 0.5, 0.5, 0);
            cairo_mask_surface($cr, cairo_get_target($secondCr), 0, 0);
            cairo_destroy($secondCr);
        }],

        // a8-clear.c
        'a8-clear' => [40, 40, static function (cairo_t $cr, int $width, int $height): void {
            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_paint($cr);

            cairo_push_group_with_content($cr, CAIRO_CONTENT_ALPHA);
            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);
            cairo_move_to($cr, 0, 0);
            cairo_line_to($cr, $width, $height);
            cairo_set_operator($cr, CAIRO_OPERATOR_CLEAR);
            cairo_set_line_width($cr, 10);
            cairo_stroke($cr);
            $mask = cairo_pop_group($cr);

            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_mask($cr, $mask);
            cairo_pattern_destroy($mask);
        }],

        // a1-fill.c
        'a1-fill' => [100, 100, static function (cairo_t $cr, int $width, int $height): void {
            $a1 = cairo_image_surface_create(CAIRO_FORMAT_A1, 100, 100);
            $cr2 = cairo_create($a1);
            cairo_surface_destroy($a1);

            cairo_set_operator($cr2, CAIRO_OPERATOR_SOURCE);
            cairo_rectangle($cr2, 10, 10, 80, 80);
            cairo_set_source_rgb($cr2, 1, 1, 1);
            cairo_fill($cr2);
            cairo_rectangle($cr2, 20, 20, 60, 60);
            cairo_set_source_rgb($cr2, 0, 0, 0);
            cairo_fill($cr2);

            $a1 = cairo_surface_reference(cairo_get_target($cr2));
            cairo_destroy($cr2);

            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);

            cairo_set_source_rgb($cr, 1, 0, 0);
            cairo_mask_surface($cr, $a1, 0, 0);
            cairo_surface_destroy($a1);
        }],

        // rgb24-ignore-alpha.c
        'rgb24-ignore-alpha' => [2, 2, static function (cairo_t $cr, int $width, int $height): void {
            $surface = ct_data_surface(pack('V4', 0xff00ff00, 0x8800ff00, 0x4400ff00, 0x0000ff00), CAIRO_FORMAT_RGB24, 2, 2, 8);
            cairo_set_source_surface($cr, $surface, 0, 0);
            cairo_paint($cr);
            cairo_surface_finish($surface);
            cairo_surface_destroy($surface);
        }],

        // record-transform-paint.c
        'record-transform-paint' => [512, 512, static function (cairo_t $cr, int $width, int $height): void {
            $surface2 = cairo_recording_surface_create(CAIRO_CONTENT_COLOR_ALPHA, null);
            $cr2 = cairo_create($surface2);
            $surface3 = cairo_recording_surface_create(CAIRO_CONTENT_COLOR_ALPHA, null);
            $cr3 = cairo_create($surface3);
            $pattern4 = cairo_pattern_create_linear(0.0, 0.0, $width, $height);
            cairo_pattern_add_color_stop_rgb($pattern4, 0, 0, 1, 0);
            cairo_pattern_add_color_stop_rgb($pattern4, 1, 0, 0, 1);
            cairo_set_source($cr3, $pattern4);
            cairo_paint($cr3);

            $pattern3 = cairo_pattern_create_for_surface($surface3);
            $matrix3 = new cairo_matrix_t();
            cairo_matrix_init_scale($matrix3, 2, 2);
            cairo_pattern_set_matrix($pattern3, $matrix3);
            cairo_set_source($cr2, $pattern3);
            cairo_paint($cr2);

            $pattern2 = cairo_pattern_create_for_surface($surface2);
            $matrix2 = new cairo_matrix_t();
            cairo_matrix_init_scale($matrix2, 5, 5);
            cairo_pattern_set_matrix($pattern2, $matrix2);
            cairo_set_source($cr, $pattern2);
            cairo_paint($cr);
        }],

        // bilevel-image.c
        'bilevel-image' => [12, 4, static function (cairo_t $cr, int $width, int $height): void {
            $rgbx = pack('V4', 0xffff0000, 0xff00ff00, 0xff0000ff, 0x00000000);

            cairo_set_source_rgb($cr, 1, 1, 1);
            cairo_paint($cr);

            $mask = ct_data_surface(str_repeat($rgbx, 12), CAIRO_FORMAT_ARGB32, 12, 4, 48);
            cairo_set_source_surface($cr, $mask, 0, 0);
            cairo_pattern_set_filter(cairo_get_source($cr), CAIRO_FILTER_NEAREST);
            cairo_paint($cr);

            cairo_surface_finish($mask);
            cairo_surface_destroy($mask);
        }],

        // get-group-target.c
        'get-group-target' => [8, 8, static function (cairo_t $cr, int $width, int $height): void {
            $pad = 2;
            cairo_set_source_rgb($cr, 0.0, 0.0, 1.0);
            cairo_paint($cr);

            cairo_rectangle($cr, $pad, $pad, $width - 2 * $pad, $height - 2 * $pad);
            cairo_clip($cr);

            cairo_set_source_rgb($cr, 1.0, 0.0, 0.0);
            cairo_paint($cr);

            cairo_push_group($cr);
            $group = cairo_get_group_target($cr);
            cairo_set_source_rgb($cr, 0.0, 1.0, 0.0);
            cairo_surface_get_device_offset($group, $x, $y);
            cairo_rectangle($cr, -$x, -$y, $width + 2 * $x, $height + 2 * $y);
            cairo_fill($cr);
            cairo_pop_group_to_source($cr);
            cairo_paint($cr);
        }],
    ];
}

/** paint-repeat.c and filter-nearest-offset.c's 4x4 stamp: white, red, green and blue quarters. */
function ct_quad_pixels(): string
{
    return pack('V*',
        0xffffffff, 0xffffffff, 0xffff0000, 0xffff0000,
        0xffffffff, 0xffffffff, 0xffff0000, 0xffff0000,
        0xff00ff00, 0xff00ff00, 0xff0000ff, 0xff0000ff,
        0xff00ff00, 0xff00ff00, 0xff0000ff, 0xff0000ff,
    );
}

/** subsurface-repeat.c and subsurface-pad.c's draw(): four squares drawn into a subsurface, then filled around with $extend. */
function ct_subsurface_quad(cairo_t $cr, int $width, int $height, int $extend): void
{
    cairo_set_source_rgb($cr, .5, .5, .5);
    cairo_paint($cr);

    $region = cairo_surface_create_for_rectangle(cairo_get_target($cr), 20, 20, 20, 20);
    $c = cairo_create($region);
    cairo_surface_destroy($region);
    foreach ([[1, 1, 1, 0, 0], [1, 0, 0, 10, 0], [0, 1, 0, 0, 10], [0, 0, 1, 10, 10]] as [$r, $g, $b, $x, $y]) {
        cairo_set_source_rgb($c, $r, $g, $b);
        cairo_rectangle($c, $x, $y, 10, 10);
        cairo_fill($c);
    }

    cairo_set_source_surface($cr, cairo_get_target($c), 20, 20);
    cairo_destroy($c);
    cairo_pattern_set_extend(cairo_get_source($cr), $extend);
    cairo_rectangle($cr, 0, 0, $width, $height);
    cairo_rectangle($cr, 20, 40, 20, -20);
    cairo_fill($cr);
}

/** operator.c and operator-alpha.c's draw(): a red square, then a square in $source with each operator up to SATURATE. */
function ct_operators(cairo_t $cr, Closure $source): void
{
    $size = 10;
    $pad = 3;
    cairo_translate($cr, $pad, $pad);
    for ($n = 0; $n <= CAIRO_OPERATOR_SATURATE; $n++) {
        cairo_reset_clip($cr);
        cairo_rectangle($cr, 0, 0, $size, $size);
        cairo_clip($cr);

        cairo_set_source_rgb($cr, 1, 0, 0);
        cairo_set_operator($cr, CAIRO_OPERATOR_OVER);
        cairo_rectangle($cr, 0, 0, $size - $pad, $size - $pad);
        cairo_fill($cr);

        $source($cr);
        cairo_set_operator($cr, $n);
        cairo_rectangle($cr, $pad, $pad, $size - $pad, $size - $pad);
        cairo_fill($cr);

        cairo_translate($cr, $size + $pad, 0);
    }
}

/** joins-star.c and joins-loop.c's draw(): the path stroked with each join, then again flipped vertically. */
function ct_joins(cairo_t $cr, int $height, Closure $path): void
{
    $joins = static function (cairo_t $cr) use ($path): void {
        $size = 80.;
        $pad = 10.;
        cairo_save($cr);
        cairo_translate($cr, $pad, $pad);
        foreach ([CAIRO_LINE_JOIN_BEVEL, CAIRO_LINE_JOIN_ROUND, CAIRO_LINE_JOIN_MITER] as $join) {
            $path($cr);
            cairo_set_line_join($cr, $join);
            cairo_stroke($cr);
            cairo_translate($cr, $size + $pad, 0.);
        }
        cairo_restore($cr);
    };

    cairo_set_source_rgb($cr, 1.0, 1.0, 1.0);
    cairo_paint($cr);
    cairo_set_source_rgb($cr, 0.0, 0.0, 0.0);
    cairo_set_line_width($cr, 10.);
    $joins($cr);
    cairo_translate($cr, 0, $height);
    cairo_scale($cr, 1, -1);
    $joins($cr);
}

dataset('cairo drawings', static function (): array {
    $cases = [];
    foreach (ct_drawings() as $name => [$width, $height, $draw]) {
        $cases[$name] = [$name, $width, $height, $draw];
    }

    return $cases;
});

it('draws what cairo\'s reference image shows', function (string $name, int $width, int $height, Closure $draw): void {
    $surface = ct_render($width, $height, $draw);
    $drawn = ct_normalized(ct_png($surface));
    cairo_surface_destroy($surface);

    expect($drawn === ct_normalized(file_get_contents(ct_reference($name))))->toBeTrue("$name differs from its reference image");
})->with('cairo drawings');

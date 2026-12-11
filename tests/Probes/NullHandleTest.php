<?php

declare(strict_types=1);

// Site cairo-null-handle (outcome 1): a handle holding NULL (released by its *_destroy(), a scoped handle whose
// callback returned, or made by fromPointer(0)) is refused in the functions tools/sweep.php --null shows cairo
// dereferencing NULL in. The ones cairo checks itself (tools/nullpass.txt) pass NULL through.

beforeEach(fn () => ct_require_probe_build());

it('refuses a context made from address 0, which cairo_status dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        return cairo_status(cairo_t::fromPointer(0));
    PHP;

    $kept = ct_child($code);
    $off = ct_child($code, 'cairo-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: cairo_status(): Argument #1 ($cr) holds NULL: its *_destroy() released it, the callback that gave it returned, or it was made from address 0')
        ->and($off['signal'])->toBe(CT_SIGSEGV);
});

it('refuses a surface its destroy released, which cairo_surface_flush dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 4, 4);
        cairo_surface_destroy($surface);
        cairo_surface_flush($surface);

        return 'flushed';
    PHP;

    $kept = ct_child($code);
    $off = ct_child($code, 'cairo-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: cairo_surface_flush(): Argument #1 ($surface) holds NULL: its *_destroy() released it, the callback that gave it returned, or it was made from address 0')
        ->and($off['signal'])->toBe(CT_SIGSEGV);
});

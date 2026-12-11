<?php

declare(strict_types=1);

it('reports cairo 1.18.6 as it runs', function (): void {
    expect(cairo_version())->toBe(11806)
        ->and(cairo_version_string())->toBe('1.18.6');
});

it('states the version cairo was compiled as', function (): void {
    expect(CAIRO_VERSION_MAJOR)->toBe(1)
        ->and(CAIRO_VERSION_MINOR)->toBe(18)
        ->and(CAIRO_VERSION_MICRO)->toBe(6)
        ->and(CAIRO_VERSION)->toBe(cairo_version())
        ->and(CAIRO_VERSION_STRING)->toBe(cairo_version_string());
});

it('prints the extension version, the cairo version, and both upstream commits', function (): void {
    ob_start();
    phpinfo(INFO_MODULES);
    $info = ob_get_clean();

    expect($info)->toContain('0.11.0')
        ->and($info)->toContain('1.18.6')
        ->and($info)->toContain('018b3424a10ecd37450360f21454ecf0f3007e17')
        ->and($info)->toContain('9cc163c9da0fb4da430641715313d95a6ec466d9');
});

<?php

declare(strict_types=1);

it('runs the system cairo, 1.18.0 or newer, as one version in both forms', function (): void {
    [$major, $minor, $micro] = array_map('intval', explode('.', cairo_version_string()));

    expect(cairo_version())->toBe($major * 10000 + $minor * 100 + $micro)
        ->and(cairo_version())->toBeGreaterThanOrEqual(11800);
});

it('states the version of the cairo headers it was compiled against', function (): void {
    expect(CAIRO_VERSION)->toBe(CAIRO_VERSION_MAJOR * 10000 + CAIRO_VERSION_MINOR * 100 + CAIRO_VERSION_MICRO)
        ->and(CAIRO_VERSION_STRING)->toBe(CAIRO_VERSION_MAJOR.'.'.CAIRO_VERSION_MINOR.'.'.CAIRO_VERSION_MICRO)
        ->and(CAIRO_VERSION)->toBeGreaterThanOrEqual(11800);
});

it('prints the extension version and the cairo version', function (): void {
    ob_start();
    phpinfo(INFO_MODULES);
    $info = ob_get_clean();

    expect($info)->toContain('0.11.0')
        ->and($info)->toContain(cairo_version_string());
});

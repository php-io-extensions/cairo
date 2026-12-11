<?php

/** @generate-class-entries */

/* cairo.h and cairo-version.h: the version cairo was compiled as, and the one it runs as; cairo's debug reset. */

/**
 * @var int
 * @cvalue CAIRO_VERSION_MAJOR
 */
const CAIRO_VERSION_MAJOR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_VERSION_MINOR
 */
const CAIRO_VERSION_MINOR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_VERSION_MICRO
 */
const CAIRO_VERSION_MICRO = UNKNOWN;

/**
 * CAIRO_VERSION_ENCODE(CAIRO_VERSION_MAJOR, CAIRO_VERSION_MINOR, CAIRO_VERSION_MICRO).
 *
 * @var int
 * @cvalue CAIRO_VERSION
 */
const CAIRO_VERSION = UNKNOWN;

/**
 * CAIRO_VERSION_STRINGIZE(CAIRO_VERSION_MAJOR, CAIRO_VERSION_MINOR, CAIRO_VERSION_MICRO).
 *
 * @var string
 * @cvalue CAIRO_VERSION_STRING
 */
const CAIRO_VERSION_STRING = UNKNOWN;

function cairo_version(): int {}

function cairo_version_string(): string {}

/** Resets cairo's caches and static data. cairo's own rule: only when no cairo object is left. */
function cairo_debug_reset_static_data(): void {}

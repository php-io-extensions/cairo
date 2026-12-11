<?php

/** @generate-function-entries */

/* cairo-tee.h: tee surfaces. */

function cairo_tee_surface_create(cairo_surface_t $primary): ?cairo_surface_t {}

function cairo_tee_surface_add(cairo_surface_t $abstract_surface, cairo_surface_t $target): void {}

function cairo_tee_surface_remove(cairo_surface_t $abstract_surface, cairo_surface_t $target): void {}

function cairo_tee_surface_index(cairo_surface_t $abstract_surface, int $index): ?cairo_surface_t {}

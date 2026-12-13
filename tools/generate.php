<?php

// Writes src/<group>.c and stubs/cairo_<group>.stub.php for the twelve function groups: each group's hand-written
// functions from tools/hand/ first, then a written-out ZEND_FUNCTION and stub declaration for every other function
// of the bound headers. Prints a JSON report of the functions it left to tools/hand/.
// stubs/cairo_types.stub.php (classes and constants) is kept by hand.
//
// Usage, from the repository root: php tools/generate.php "$(pkg-config --variable=includedir cairo)/cairo" <scratch dir for the parts> .
// then: php <php-src>/build/gen_stub.php stubs/

[$_, $src, $outdir] = $argv;

$headers = ['cairo.h' => null, 'cairo-pdf.h' => 'pdf', 'cairo-ps.h' => 'ps', 'cairo-svg.h' => 'svg', 'cairo-script.h' => 'script', 'cairo-tee.h' => 'tee', 'cairo-ft.h' => 'ft'];

// "function:parameter" pairs tools/sweep.php shows cairo checking for NULL itself: those pass NULL through.
$nullPass = is_file(__DIR__.'/nullpass.txt') ? array_filter(array_map('trim', file(__DIR__.'/nullpass.txt'))) : [];
// "function:parameter" strings tools/sweep.php shows cairo dereferencing when NULL: those take string, the rest ?string.
$nullStringCrash = is_file(__DIR__.'/nullstringcrash.txt') ? array_filter(array_map('trim', file(__DIR__.'/nullstringcrash.txt'))) : [];

// The filenames cairo opens: PHP paths (no NUL bytes) under open_basedir. Refused, a function returns what it returns
// when cairo cannot open the file: NULL for a handle, CAIRO_STATUS_WRITE_ERROR for cairo_surface_write_to_png().
$paths = [
    'cairo_surface_write_to_png:filename', 'cairo_image_surface_create_from_png:filename',
    'cairo_pdf_surface_create:filename', 'cairo_ps_surface_create:filename', 'cairo_svg_surface_create:filename',
    'cairo_script_create:filename',
];

$handles = [
    'cairo_t' => 'phpcairo_ce_cairo_t', 'cairo_surface_t' => 'phpcairo_ce_cairo_surface_t',
    'cairo_device_t' => 'phpcairo_ce_cairo_device_t', 'cairo_pattern_t' => 'phpcairo_ce_cairo_pattern_t',
    'cairo_font_face_t' => 'phpcairo_ce_cairo_font_face_t', 'cairo_scaled_font_t' => 'phpcairo_ce_cairo_scaled_font_t',
    'cairo_region_t' => 'phpcairo_ce_cairo_region_t', 'cairo_font_options_t' => 'phpcairo_ce_cairo_font_options_t',
];
$structs = [
    'cairo_matrix_t' => 'matrix', 'cairo_rectangle_int_t' => 'rectangle_int', 'cairo_rectangle_t' => 'rectangle',
    'cairo_text_extents_t' => 'text_extents', 'cairo_font_extents_t' => 'font_extents',
];
$structCe = [
    'cairo_matrix_t' => 'phpcairo_ce_cairo_matrix_t', 'cairo_rectangle_int_t' => 'phpcairo_ce_cairo_rectangle_int_t',
    'cairo_rectangle_t' => 'phpcairo_ce_cairo_rectangle_t', 'cairo_text_extents_t' => 'phpcairo_ce_cairo_text_extents_t',
    'cairo_font_extents_t' => 'phpcairo_ce_cairo_font_extents_t',
];

// Written by hand: callbacks, lists, records, user data, addresses, releases.
$custom = [
    'cairo_version', 'cairo_version_string',
    'cairo_destroy', 'cairo_surface_destroy', 'cairo_pattern_destroy', 'cairo_font_face_destroy', 'cairo_scaled_font_destroy',
    'cairo_device_destroy', 'cairo_region_destroy', 'cairo_font_options_destroy', 'cairo_path_destroy', 'cairo_rectangle_list_destroy',
    'cairo_font_options_create', 'cairo_font_options_copy',
    'cairo_get_user_data', 'cairo_set_user_data', 'cairo_surface_get_user_data', 'cairo_surface_set_user_data',
    'cairo_pattern_get_user_data', 'cairo_pattern_set_user_data', 'cairo_font_face_get_user_data', 'cairo_font_face_set_user_data',
    'cairo_scaled_font_get_user_data', 'cairo_scaled_font_set_user_data', 'cairo_device_get_user_data', 'cairo_device_set_user_data',
    'cairo_set_dash', 'cairo_get_dash', 'cairo_copy_path', 'cairo_copy_path_flat', 'cairo_append_path', 'cairo_copy_clip_rectangle_list',
    'cairo_glyph_allocate', 'cairo_glyph_free', 'cairo_text_cluster_allocate', 'cairo_text_cluster_free',
    'cairo_show_glyphs', 'cairo_show_text_glyphs', 'cairo_glyph_path', 'cairo_glyph_extents', 'cairo_scaled_font_glyph_extents',
    'cairo_scaled_font_text_to_glyphs',
    'cairo_user_font_face_set_init_func', 'cairo_user_font_face_set_render_glyph_func', 'cairo_user_font_face_set_render_color_glyph_func',
    'cairo_user_font_face_set_text_to_glyphs_func', 'cairo_user_font_face_set_unicode_to_glyph_func', 'cairo_user_font_face_get_init_func',
    'cairo_user_font_face_get_render_glyph_func', 'cairo_user_font_face_get_render_color_glyph_func', 'cairo_user_font_face_get_text_to_glyphs_func',
    'cairo_user_font_face_get_unicode_to_glyph_func', 'cairo_user_font_face_create',
    'cairo_surface_observer_add_paint_callback', 'cairo_surface_observer_add_mask_callback', 'cairo_surface_observer_add_fill_callback',
    'cairo_surface_observer_add_stroke_callback', 'cairo_surface_observer_add_glyphs_callback', 'cairo_surface_observer_add_flush_callback',
    'cairo_surface_observer_add_finish_callback', 'cairo_surface_observer_print', 'cairo_device_observer_print',
    'cairo_surface_write_to_png_stream', 'cairo_image_surface_create_from_png_stream', 'cairo_surface_get_mime_data', 'cairo_surface_set_mime_data',
    'cairo_image_surface_create_for_data', 'cairo_image_surface_get_data', 'cairo_surface_unmap_image',
    'cairo_pattern_create_raster_source', 'cairo_raster_source_pattern_set_callback_data', 'cairo_raster_source_pattern_get_callback_data',
    'cairo_raster_source_pattern_set_acquire', 'cairo_raster_source_pattern_get_acquire', 'cairo_raster_source_pattern_set_snapshot',
    'cairo_raster_source_pattern_get_snapshot', 'cairo_raster_source_pattern_set_copy', 'cairo_raster_source_pattern_get_copy',
    'cairo_raster_source_pattern_set_finish', 'cairo_raster_source_pattern_get_finish',
    'cairo_pattern_get_surface', 'cairo_mesh_pattern_get_path', 'cairo_region_create_rectangles',
    'cairo_pdf_surface_create_for_stream', 'cairo_ps_surface_create_for_stream', 'cairo_svg_surface_create_for_stream', 'cairo_script_create_for_stream',
    'cairo_pdf_get_versions', 'cairo_ps_get_levels', 'cairo_svg_get_versions', 'cairo_script_write_comment',
    'cairo_region_get_rectangle', 'cairo_debug_reset_static_data',
    'cairo_push_group_with_content', 'cairo_device_acquire', 'cairo_device_release', 'cairo_surface_set_device_scale',
    'cairo_ft_font_face_set_synthesize', 'cairo_ft_font_face_unset_synthesize', 'cairo_ft_font_face_get_synthesize',
    'cairo_ft_scaled_font_lock_face', 'cairo_ft_scaled_font_unlock_face',
];

// Functions returning a handle that hand over a reference: everything else returning a handle borrows.
$newRef = '/^(cairo_create|cairo_reference|cairo_pop_group|cairo_\w+_reference|cairo_\w*_create\w*|cairo_surface_create_\w+|cairo_surface_map_to_image|cairo_region_copy|cairo_pattern_create_\w+|cairo_toy_font_face_create|cairo_scaled_font_create|cairo_script_create|cairo_tee_surface_create)$/';

// Strings C accepts as NULL.
$nullableString = [
    'cairo_tag_begin:attributes', 'cairo_pdf_surface_create:filename', 'cairo_ps_surface_create:filename', 'cairo_svg_surface_create:filename',
    'cairo_pdf_surface_add_outline:link_attribs', 'cairo_font_options_set_variations:variations',
];
// Struct pointers C accepts as NULL.
$nullableStruct = ['cairo_surface_map_to_image:extents', 'cairo_recording_surface_create:extents', 'cairo_scaled_font_create:options'];

$groups = [
    'ft' => '/^cairo_ft_/', 'pdf' => '/^cairo_pdf_/', 'ps' => '/^cairo_ps_/', 'svg' => '/^cairo_svg_/', 'script' => '/^cairo_script_/', 'tee' => '/^cairo_tee_/',
    'matrix' => '/^cairo_matrix_/', 'region' => '/^cairo_region_/',
    'pattern' => '/^(cairo_pattern_|cairo_mesh_pattern_|cairo_raster_source_)/',
    'text' => '/^(cairo_glyph_|cairo_text_cluster_|cairo_font_options_|cairo_select_font_face|cairo_set_font_|cairo_get_font_|cairo_set_scaled_font|cairo_get_scaled_font|cairo_show_text|cairo_show_glyphs|cairo_text_path|cairo_glyph_path|cairo_text_extents|cairo_glyph_extents|cairo_font_extents|cairo_font_face_|cairo_scaled_font_|cairo_toy_font_face_|cairo_user_font_face_|cairo_user_scaled_font_)/',
    'surface' => '/^(cairo_surface_|cairo_image_surface_|cairo_format_stride|cairo_recording_surface_|cairo_device_)/',
    'version' => '/^(cairo_version|cairo_debug_)/',
    'context' => '/^cairo_/',
];

function prototypes(string $file): array
{
    $code = file_get_contents($file);
    $code = preg_replace('~/\*.*?\*/~s', '', $code);
    preg_match_all('/^cairo_public\s+(.*?);/ms', $code, $m);
    $out = [];
    foreach ($m[1] as $decl) {
        $decl = preg_replace('/\s+/', ' ', $decl);
        if (! preg_match('/^(.*?)\b(cairo_\w+)\s*\((.*)\)$/', $decl, $p)) {
            continue;
        }
        $ret = trim($p[1]);
        $params = [];
        if (trim($p[3]) !== 'void') {
            foreach (explode(',', $p[3]) as $param) {
                $param = trim($param);
                preg_match('/^(.*?)(\w+)$/', $param, $q);
                $params[] = ['type' => trim(preg_replace('/\s+/', ' ', str_replace('*', ' * ', $q[1]))), 'name' => $q[2]];
            }
        }
        $out[$p[2]] = ['ret' => preg_replace('/\s+/', ' ', str_replace('*', ' * ', $ret)), 'params' => $params];
    }
    return $out;
}

function norm(string $t): string
{
    return trim(preg_replace('/\s+/', ' ', $t));
}

$all = [];
foreach ($headers as $h => $_) {
    foreach (prototypes("$src/$h") as $name => $proto) {
        $all[$name] = $proto;
    }
}

$enumTypes = [];
foreach (array_keys($headers) as $h) {
    preg_match_all('/}\s*(cairo_\w+_t)\s*;/', preg_replace('~/\*.*?\*/~s', '', file_get_contents("$src/$h")), $m);
    foreach ($m[1] as $t) {
        $enumTypes[$t] = true;
    }
}
foreach (['cairo_matrix_t', 'cairo_rectangle_int_t', 'cairo_rectangle_t', 'cairo_rectangle_list_t', 'cairo_glyph_t', 'cairo_text_cluster_t', 'cairo_text_extents_t', 'cairo_font_extents_t', 'cairo_path_t', 'cairo_user_data_key_t'] as $s) {
    unset($enumTypes[$s]);
}
$enumTypes['cairo_bool_t'] = false;

$skipped = [];
$byGroup = [];

foreach ($all as $name => $proto) {
    if (in_array($name, $custom, true)) {
        $skipped[$name] = 'custom';
        continue;
    }
    $group = null;
    foreach ($groups as $g => $re) {
        if (preg_match($re, $name)) {
            $group = $g;
            break;
        }
    }

    $phpParams = [];
    $decls = [];
    $parse = [];
    $pre = [];
    $args = [];
    $post = [];
    $cleanup = [];
    $ok = true;
    $min = count($proto['params']);
    $pos = 0;
    foreach ($proto['params'] as $param) {
        $pos++;
        $t = norm($param['type']);
        $n = $param['name'];
        $bare = norm(str_replace(['const', '*'], '', $t));
        $ptr = substr_count($t, '*');
        $key = "$name:$n";
        if ($ptr === 1 && isset($handles[$bare])) {
            $phpParams[] = "$bare \$$n";
            $decls[] = "zval *z_$n;";
            $parse[] = "Z_PARAM_OBJECT_OF_CLASS(z_$n, {$handles[$bare]})";
            $decls[] = "$bare *$n;";
            if (in_array($key, $nullPass, true)) {
                $pre[] = "$n = phpcairo_ptr(z_$n);";
            } else {
                $pre[] = "$n = phpcairo_live(z_$n, $pos);\n\tif ($n == NULL && EG(exception) != NULL) {\n\t\tRETURN_THROWS();\n\t}";
            }
            $args[] = str_contains($t, 'const') ? "$n" : $n;
        } elseif ($t === 'FT_Face' || $t === 'FcPattern *') {
            $phpParams[] = "int \$$n";
            $decls[] = "zend_long $n;";
            $parse[] = "Z_PARAM_LONG($n)";
            $args[] = '('.($t === 'FT_Face' ? 'FT_Face' : 'FcPattern *').") (uintptr_t) $n";
        } elseif ($ptr === 0 && $t === 'double') {
            $phpParams[] = "float \$$n";
            $decls[] = "double $n;";
            $parse[] = "Z_PARAM_DOUBLE($n)";
            $args[] = $n;
        } elseif ($ptr === 0 && in_array($t, ['int', 'unsigned int', 'unsigned long'], true)) {
            $phpParams[] = "int \$$n";
            $decls[] = "zend_long $n;";
            $parse[] = "Z_PARAM_LONG($n)";
            $args[] = "($t) $n";
        } elseif ($ptr === 0 && $t === 'cairo_bool_t') {
            $phpParams[] = "bool \$$n";
            $decls[] = "bool $n;";
            $parse[] = "Z_PARAM_BOOL($n)";
            $args[] = "(cairo_bool_t) $n";
        } elseif ($ptr === 0 && isset($enumTypes[$t])) {
            $phpParams[] = "int \$$n";
            $decls[] = "zend_long $n;";
            $parse[] = "Z_PARAM_LONG($n)";
            $args[] = "($t) $n";
        } elseif ($t === 'const char *') {
            $path = in_array($key, $paths, true);
            $zparam = $path ? 'Z_PARAM_PATH_STR' : 'Z_PARAM_STR';
            if (! in_array($key, $nullStringCrash, true)) {
                $phpParams[] = "?string \$$n";
                $decls[] = "zend_string *$n = NULL;";
                $parse[] = "{$zparam}_OR_NULL($n)";
                $args[] = "$n != NULL ? ZSTR_VAL($n) : NULL";
                if ($path) {
                    $pre[] = "if ($n != NULL && php_check_open_basedir(ZSTR_VAL($n))) {\n\t\t%REFUSED%\n\t}";
                }
            } else {
                $phpParams[] = "string \$$n";
                $decls[] = "zend_string *$n;";
                $parse[] = "$zparam($n)";
                $args[] = "ZSTR_VAL($n)";
                if ($path) {
                    $pre[] = "if (php_check_open_basedir(ZSTR_VAL($n))) {\n\t\t%REFUSED%\n\t}";
                }
            }
        } elseif ($ptr === 1 && isset($structs[$bare])) {
            $s = $structs[$bare];
            $const = str_starts_with($t, 'const');
            $nullable = in_array($key, $nullableStruct, true);
            $phpParams[] = ($nullable ? '?' : '')."$bare \$$n";
            $decls[] = "zval *z_$n".($nullable ? ' = NULL' : '').";";
            $decls[] = "$bare $n;";
            $parse[] = $nullable ? "Z_PARAM_OBJECT_OF_CLASS_OR_NULL(z_$n, {$structCe[$bare]})" : "Z_PARAM_OBJECT_OF_CLASS(z_$n, {$structCe[$bare]})";
            if ($nullable) {
                $pre[] = "if (z_$n != NULL && !phpcairo_{$s}_in(z_$n, &$n)) {\n\t\tRETURN_THROWS();\n\t}";
                $args[] = "z_$n != NULL ? &$n : NULL";
            } else {
                $pre[] = "if (!phpcairo_{$s}_in(z_$n, &$n)) {\n\t\tRETURN_THROWS();\n\t}";
                $args[] = "&$n";
            }
            if (! $const) {
                $post[] = $nullable ? "if (z_$n != NULL) {\n\t\tphpcairo_{$s}_out(z_$n, &$n);\n\t}" : "phpcairo_{$s}_out(z_$n, &$n);";
            }
        } elseif ($t === 'double *') {
            $phpParams[] = "mixed &\$$n";
            $decls[] = "zval *z_$n;";
            $decls[] = "double $n;";
            $parse[] = "Z_PARAM_ZVAL(z_$n)";
            $pre[] = "$n = phpcairo_get_double(z_$n);";
            $args[] = "&$n";
            $post[] = "phpcairo_set_double(z_$n, $n);";
        } elseif (in_array($t, ['int *', 'unsigned int *'], true)) {
            $ct = str_replace(' *', '', $t);
            $phpParams[] = "mixed &\$$n";
            $decls[] = "zval *z_$n;";
            $decls[] = "$ct $n;";
            $parse[] = "Z_PARAM_ZVAL(z_$n)";
            $pre[] = "$n = ($ct) phpcairo_get_long(z_$n);";
            $args[] = "&$n";
            $post[] = "phpcairo_set_long(z_$n, (zend_long) $n);";
        } else {
            $ok = false;
            $skipped[$name] = "param $t $n";
            break;
        }
    }
    if (! $ok) {
        continue;
    }

    // return
    $r = norm($proto['ret']);
    $rbare = norm(str_replace(['const', '*'], '', $r));
    $call = "$name(".implode(', ', $args).")";
    $phpRet = null;
    $ret = null;
    if ($r === 'void') {
        $phpRet = 'void';
        $ret = "$call;";
    } elseif ($r === 'double') {
        $phpRet = 'float';
        $ret = "double result = $call;";
        $post[] = 'RETVAL_DOUBLE(result);';
    } elseif (in_array($r, ['int', 'unsigned int', 'unsigned long'], true) || isset($enumTypes[$r]) && $r !== 'cairo_bool_t') {
        $phpRet = 'int';
        $ret = "zend_long result = (zend_long) $call;";
        $post[] = 'RETVAL_LONG(result);';
    } elseif ($r === 'cairo_bool_t') {
        $phpRet = 'bool';
        $ret = "bool result = $call;";
        $post[] = 'RETVAL_BOOL(result);';
    } elseif ($r === 'FT_Face') {
        $phpRet = 'int';
        $ret = "FT_Face result = $call;";
        $post[] = 'RETVAL_LONG((zend_long) (uintptr_t) result);';
    } elseif ($r === 'const char *') {
        $phpRet = '?string';
        $ret = "const char *result = $call;";
        $post[] = "if (result != NULL) {\n\t\tRETVAL_STRING(result);\n\t} else {\n\t\tRETVAL_NULL();\n\t}";
    } elseif (substr_count($r, '*') === 1 && isset($handles[$rbare])) {
        $phpRet = "?$rbare";
        $ret = "$rbare *result = $call;";
        $how = preg_match($newRef, $name) ? 'phpcairo_adopt' : 'phpcairo_borrow';
        $post[] = "$how(return_value, result, {$handles[$rbare]});";
    } else {
        $skipped[$name] = "return $r";
        continue;
    }

    $refused = $phpRet === 'int' ? 'RETURN_LONG(CAIRO_STATUS_WRITE_ERROR);' : 'RETURN_NULL();';
    $pre = str_replace('%REFUSED%', $refused, $pre);

    $c = "ZEND_FUNCTION($name)\n{\n";
    foreach ($decls as $d) {
        $c .= "\t$d\n";
    }
    if ($decls !== []) {
        $c .= "\n";
    }
    if ($parse === []) {
        $c .= "\tZEND_PARSE_PARAMETERS_NONE();\n\n";
    } else {
        $c .= "\tZEND_PARSE_PARAMETERS_START($min, $min)\n";
        foreach ($parse as $p) {
            $c .= "\t\t$p\n";
        }
        $c .= "\tZEND_PARSE_PARAMETERS_END();\n\n";
    }
    foreach ($pre as $p) {
        $c .= "\t$p\n";
    }
    $c .= "\t$ret\n";
    foreach ($post as $p) {
        $c .= "\t$p\n";
    }
    $c .= "}\n";

    $stub = "function $name(".implode(', ', $phpParams)."): $phpRet {}\n";
    $byGroup[$group][] = ['name' => $name, 'c' => $c, 'stub' => $stub];
}

@mkdir($outdir, 0777, true);
foreach ($byGroup as $g => $fns) {
    file_put_contents("$outdir/$g.c.part", implode("\n", array_column($fns, 'c')));
    file_put_contents("$outdir/$g.stub.part", implode("\n", array_column($fns, 'stub')));
}
$counts = array_map('count', $byGroup);
echo json_encode(['generated' => $counts, 'total' => array_sum($counts), 'skipped' => $skipped, 'all' => count($all)], JSON_PRETTY_PRINT), "\n";

// ---- assembly: src/<group>.c and stubs/cairo_<group>.stub.php ----
$ext = $argv[3] ?? null;
if ($ext !== null) {
    $about = [
        'context' => ['cairo.h: the drawing context, cairo_t, and its paths, clips, sources and state.', []],
        'text' => ['cairo.h: text, glyphs, font options, font faces, scaled fonts, toy and user fonts.', []],
        'surface' => ['cairo.h: surfaces, image and recording surfaces, observers, devices, PNG and mime data.', []],
        'pattern' => ['cairo.h: patterns: solid, surface, gradient, mesh and raster-source.', []],
        'matrix' => ['cairo.h: cairo_matrix_t.', []],
        'region' => ['cairo.h: cairo_region_t.', []],
        'pdf' => ['cairo-pdf.h: PDF surfaces.', ['cairo-pdf.h']],
        'ps' => ['cairo-ps.h: PostScript surfaces.', ['cairo-ps.h']],
        'svg' => ['cairo-svg.h: SVG surfaces.', ['cairo-svg.h']],
        'script' => ['cairo-script.h: script devices and surfaces.', ['cairo-script.h']],
        'tee' => ['cairo-tee.h: tee surfaces.', ['cairo-tee.h']],
        'ft' => ['cairo-ft.h: FreeType and fontconfig fonts. FT_Face and FcPattern * cross as addresses (an ext-freetype face\'s or ext-fontconfig pattern\'s pointer()).', ['cairo-ft.h']],
    ];
    foreach ($about as $g => [$what, $includes]) {
        $hand = is_file(__DIR__."/hand/$g.c") ? file_get_contents(__DIR__."/hand/$g.c") : '';
        $handStub = is_file(__DIR__."/hand/$g.stub.php") ? file_get_contents(__DIR__."/hand/$g.stub.php") : '';
        $gen = $byGroup[$g] ?? [];
        $c = "/* $what */\n\n#include \"runtime.h\"\n";
        foreach ($includes as $inc) {
            $c .= "#include \"$inc\"\n";
        }
        $c .= "#include \"../stubs/cairo_{$g}_arginfo.h\"\n\n";
        if ($hand !== '') {
            $c .= rtrim($hand)."\n\n";
        }
        $c .= implode("\n", array_column($gen, 'c'));
        $c .= "\nvoid phpcairo_register_$g(int module_number)\n{\n\tzend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);\n}\n";
        file_put_contents("$ext/src/$g.c", $c);

        $stub = "<?php\n\n/** @generate-function-entries */\n\n/* $what */\n\n";
        if ($handStub !== '') {
            $stub .= rtrim($handStub)."\n\n";
        }
        $stub .= implode("\n", array_column($gen, 'stub'));
        file_put_contents("$ext/stubs/cairo_$g.stub.php", $stub);
    }
}

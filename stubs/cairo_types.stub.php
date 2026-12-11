<?php

/** @generate-class-entries */

/*
 * cairo.h, cairo-pdf.h, cairo-ps.h, cairo-svg.h, cairo-script.h and cairo-ft.h: the handle classes, the struct
 * classes and the constants. Every name is the C name.
 *
 * A handle holds one cairo reference (cairo_font_options_t: the options it owns). The function that made it
 * gave it that reference; a function that returns an object cairo does not hand over (cairo_get_target() and
 * the like) gives the new handle a reference of its own. Dropping the PHP object drops its reference; the
 * *_destroy() function drops it at once, after which the handle holds NULL.
 */

/** A cairo drawing context. */
final class cairo_t
{
    private function __construct() {}

    /** The native cairo_t *, 0 when the handle holds NULL. */
    public function pointer(): int {}

    /** A handle taking a new reference on the cairo_t at $pointer (cairo_reference); 0 gives a handle that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/** A cairo surface. */
final class cairo_surface_t
{
    private function __construct() {}

    /** The native cairo_surface_t *, 0 when the handle holds NULL. */
    public function pointer(): int {}

    /** A handle taking a new reference on the cairo_surface_t at $pointer (cairo_surface_reference); 0 gives a handle that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/** A cairo device. */
final class cairo_device_t
{
    private function __construct() {}

    /** The native cairo_device_t *, 0 when the handle holds NULL. */
    public function pointer(): int {}

    /** A handle taking a new reference on the cairo_device_t at $pointer (cairo_device_reference); 0 gives a handle that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/** A cairo pattern. */
final class cairo_pattern_t
{
    private function __construct() {}

    /** The native cairo_pattern_t *, 0 when the handle holds NULL. */
    public function pointer(): int {}

    /** A handle taking a new reference on the cairo_pattern_t at $pointer (cairo_pattern_reference); 0 gives a handle that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/** A cairo font face. */
final class cairo_font_face_t
{
    private function __construct() {}

    /** The native cairo_font_face_t *, 0 when the handle holds NULL. */
    public function pointer(): int {}

    /** A handle taking a new reference on the cairo_font_face_t at $pointer (cairo_font_face_reference); 0 gives a handle that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/** A cairo scaled font. */
final class cairo_scaled_font_t
{
    private function __construct() {}

    /** The native cairo_scaled_font_t *, 0 when the handle holds NULL. */
    public function pointer(): int {}

    /** A handle taking a new reference on the cairo_scaled_font_t at $pointer (cairo_scaled_font_reference); 0 gives a handle that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/** A cairo region. */
final class cairo_region_t
{
    private function __construct() {}

    /** The native cairo_region_t *, 0 when the handle holds NULL. */
    public function pointer(): int {}

    /** A handle taking a new reference on the cairo_region_t at $pointer (cairo_region_reference); 0 gives a handle that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/**
 * cairo font options. A handle made by cairo_font_options_create() or cairo_font_options_copy() owns the options:
 * dropping it destroys them. One made by fromPointer() does not.
 */
final class cairo_font_options_t
{
    private function __construct() {}

    /** The native cairo_font_options_t *, 0 when the handle holds NULL. */
    public function pointer(): int {}

    /** A handle on the cairo_font_options_t at $pointer, which it does not own; 0 gives a handle that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/**
 * A cairo_path_t. The native path is what cairo reads: cairo_copy_path(), cairo_copy_path_flat() and
 * cairo_mesh_pattern_get_path() return the one cairo allocated, and the constructor allocates one from its
 * arguments the way cairo does, so cairo_path_destroy() frees either. The properties are copies of the native
 * fields made with the object. A path made by fromPointer() is not freed when the object goes.
 */
final class cairo_path_t
{
    public int $status = 0;

    /** @var list<cairo_path_data_t> */
    public array $data = [];

    public int $num_data = 0;

    /** $num_data elements of $data, zero past the list. */
    public function __construct(int $status = 0, array $data = [], int $num_data = 0) {}

    /** The native cairo_path_t *, 0 once cairo_path_destroy() freed it. */
    public function pointer(): int {}

    /** The cairo_path_t at $pointer, which the object does not own; 0 gives one that holds NULL. */
    public static function fromPointer(int $pointer): static {}
}

/**
 * One element of a cairo_path_t's data: the union's two views of the same 16 bytes. header is
 * ['type' => int, 'length' => int], point is ['x' => float, 'y' => float].
 */
final class cairo_path_data_t
{
    /** @var array{type: int, length: int} */
    public array $header = [];

    /** @var array{x: float, y: float} */
    public array $point = [];

    public function __construct(array $header = ['type' => 0, 'length' => 0], array $point = ['x' => 0.0, 'y' => 0.0]) {}
}

/**
 * A cairo_rectangle_list_t from cairo_copy_clip_rectangle_list(), which owns it until cairo_rectangle_list_destroy().
 * The properties are copies of the native fields made with the object.
 */
final class cairo_rectangle_list_t
{
    public int $status = 0;

    /** @var list<cairo_rectangle_t> */
    public array $rectangles = [];

    public int $num_rectangles = 0;

    private function __construct() {}

    /** The native cairo_rectangle_list_t *, 0 once cairo_rectangle_list_destroy() freed it. */
    public function pointer(): int {}
}

final class cairo_matrix_t
{
    public float $xx = 0.0;
    public float $yx = 0.0;
    public float $xy = 0.0;
    public float $yy = 0.0;
    public float $x0 = 0.0;
    public float $y0 = 0.0;

    public function __construct(float $xx = 0.0, float $yx = 0.0, float $xy = 0.0, float $yy = 0.0, float $x0 = 0.0, float $y0 = 0.0) {}
}

/** A user-data key: the object is the key, as the address of a cairo_user_data_key_t is in C. */
final class cairo_user_data_key_t
{
    public int $unused = 0;

    public function __construct(int $unused = 0) {}
}

final class cairo_rectangle_int_t
{
    public int $x = 0;
    public int $y = 0;
    public int $width = 0;
    public int $height = 0;

    public function __construct(int $x = 0, int $y = 0, int $width = 0, int $height = 0) {}
}

final class cairo_rectangle_t
{
    public float $x = 0.0;
    public float $y = 0.0;
    public float $width = 0.0;
    public float $height = 0.0;

    public function __construct(float $x = 0.0, float $y = 0.0, float $width = 0.0, float $height = 0.0) {}
}

final class cairo_glyph_t
{
    public int $index = 0;
    public float $x = 0.0;
    public float $y = 0.0;

    public function __construct(int $index = 0, float $x = 0.0, float $y = 0.0) {}
}

final class cairo_text_cluster_t
{
    public int $num_bytes = 0;
    public int $num_glyphs = 0;

    public function __construct(int $num_bytes = 0, int $num_glyphs = 0) {}
}

final class cairo_text_extents_t
{
    public float $x_bearing = 0.0;
    public float $y_bearing = 0.0;
    public float $width = 0.0;
    public float $height = 0.0;
    public float $x_advance = 0.0;
    public float $y_advance = 0.0;

    public function __construct(float $x_bearing = 0.0, float $y_bearing = 0.0, float $width = 0.0, float $height = 0.0, float $x_advance = 0.0, float $y_advance = 0.0) {}
}

final class cairo_font_extents_t
{
    public float $ascent = 0.0;
    public float $descent = 0.0;
    public float $height = 0.0;
    public float $max_x_advance = 0.0;
    public float $max_y_advance = 0.0;

    public function __construct(float $ascent = 0.0, float $descent = 0.0, float $height = 0.0, float $max_x_advance = 0.0, float $max_y_advance = 0.0) {}
}

/**
 * @var string
 * @cvalue CAIRO_TAG_DEST
 */
const CAIRO_TAG_DEST = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_TAG_LINK
 */
const CAIRO_TAG_LINK = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_TAG_CONTENT
 */
const CAIRO_TAG_CONTENT = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_TAG_CONTENT_REF
 */
const CAIRO_TAG_CONTENT_REF = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_COLOR_PALETTE_DEFAULT
 */
const CAIRO_COLOR_PALETTE_DEFAULT = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_JPEG
 */
const CAIRO_MIME_TYPE_JPEG = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_PNG
 */
const CAIRO_MIME_TYPE_PNG = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_JP2
 */
const CAIRO_MIME_TYPE_JP2 = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_URI
 */
const CAIRO_MIME_TYPE_URI = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_UNIQUE_ID
 */
const CAIRO_MIME_TYPE_UNIQUE_ID = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_JBIG2
 */
const CAIRO_MIME_TYPE_JBIG2 = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_JBIG2_GLOBAL
 */
const CAIRO_MIME_TYPE_JBIG2_GLOBAL = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_JBIG2_GLOBAL_ID
 */
const CAIRO_MIME_TYPE_JBIG2_GLOBAL_ID = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_CCITT_FAX
 */
const CAIRO_MIME_TYPE_CCITT_FAX = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_CCITT_FAX_PARAMS
 */
const CAIRO_MIME_TYPE_CCITT_FAX_PARAMS = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_EPS
 */
const CAIRO_MIME_TYPE_EPS = UNKNOWN;

/**
 * @var string
 * @cvalue CAIRO_MIME_TYPE_EPS_PARAMS
 */
const CAIRO_MIME_TYPE_EPS_PARAMS = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_OUTLINE_ROOT
 */
const CAIRO_PDF_OUTLINE_ROOT = UNKNOWN;

/* cairo.h: cairo_status_t */

/**
 * @var int
 * @cvalue CAIRO_STATUS_SUCCESS
 */
const CAIRO_STATUS_SUCCESS = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_NO_MEMORY
 */
const CAIRO_STATUS_NO_MEMORY = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_RESTORE
 */
const CAIRO_STATUS_INVALID_RESTORE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_POP_GROUP
 */
const CAIRO_STATUS_INVALID_POP_GROUP = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_NO_CURRENT_POINT
 */
const CAIRO_STATUS_NO_CURRENT_POINT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_MATRIX
 */
const CAIRO_STATUS_INVALID_MATRIX = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_STATUS
 */
const CAIRO_STATUS_INVALID_STATUS = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_NULL_POINTER
 */
const CAIRO_STATUS_NULL_POINTER = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_STRING
 */
const CAIRO_STATUS_INVALID_STRING = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_PATH_DATA
 */
const CAIRO_STATUS_INVALID_PATH_DATA = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_READ_ERROR
 */
const CAIRO_STATUS_READ_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_WRITE_ERROR
 */
const CAIRO_STATUS_WRITE_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_SURFACE_FINISHED
 */
const CAIRO_STATUS_SURFACE_FINISHED = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_SURFACE_TYPE_MISMATCH
 */
const CAIRO_STATUS_SURFACE_TYPE_MISMATCH = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_PATTERN_TYPE_MISMATCH
 */
const CAIRO_STATUS_PATTERN_TYPE_MISMATCH = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_CONTENT
 */
const CAIRO_STATUS_INVALID_CONTENT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_FORMAT
 */
const CAIRO_STATUS_INVALID_FORMAT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_VISUAL
 */
const CAIRO_STATUS_INVALID_VISUAL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_FILE_NOT_FOUND
 */
const CAIRO_STATUS_FILE_NOT_FOUND = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_DASH
 */
const CAIRO_STATUS_INVALID_DASH = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_DSC_COMMENT
 */
const CAIRO_STATUS_INVALID_DSC_COMMENT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_INDEX
 */
const CAIRO_STATUS_INVALID_INDEX = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_CLIP_NOT_REPRESENTABLE
 */
const CAIRO_STATUS_CLIP_NOT_REPRESENTABLE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_TEMP_FILE_ERROR
 */
const CAIRO_STATUS_TEMP_FILE_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_STRIDE
 */
const CAIRO_STATUS_INVALID_STRIDE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_FONT_TYPE_MISMATCH
 */
const CAIRO_STATUS_FONT_TYPE_MISMATCH = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_USER_FONT_IMMUTABLE
 */
const CAIRO_STATUS_USER_FONT_IMMUTABLE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_USER_FONT_ERROR
 */
const CAIRO_STATUS_USER_FONT_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_NEGATIVE_COUNT
 */
const CAIRO_STATUS_NEGATIVE_COUNT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_CLUSTERS
 */
const CAIRO_STATUS_INVALID_CLUSTERS = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_SLANT
 */
const CAIRO_STATUS_INVALID_SLANT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_WEIGHT
 */
const CAIRO_STATUS_INVALID_WEIGHT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_SIZE
 */
const CAIRO_STATUS_INVALID_SIZE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_USER_FONT_NOT_IMPLEMENTED
 */
const CAIRO_STATUS_USER_FONT_NOT_IMPLEMENTED = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_DEVICE_TYPE_MISMATCH
 */
const CAIRO_STATUS_DEVICE_TYPE_MISMATCH = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_DEVICE_ERROR
 */
const CAIRO_STATUS_DEVICE_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_INVALID_MESH_CONSTRUCTION
 */
const CAIRO_STATUS_INVALID_MESH_CONSTRUCTION = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_DEVICE_FINISHED
 */
const CAIRO_STATUS_DEVICE_FINISHED = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_JBIG2_GLOBAL_MISSING
 */
const CAIRO_STATUS_JBIG2_GLOBAL_MISSING = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_PNG_ERROR
 */
const CAIRO_STATUS_PNG_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_FREETYPE_ERROR
 */
const CAIRO_STATUS_FREETYPE_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_WIN32_GDI_ERROR
 */
const CAIRO_STATUS_WIN32_GDI_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_TAG_ERROR
 */
const CAIRO_STATUS_TAG_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_DWRITE_ERROR
 */
const CAIRO_STATUS_DWRITE_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_SVG_FONT_ERROR
 */
const CAIRO_STATUS_SVG_FONT_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_STATUS_LAST_STATUS
 */
const CAIRO_STATUS_LAST_STATUS = UNKNOWN;

/* cairo.h: cairo_content_t */

/**
 * @var int
 * @cvalue CAIRO_CONTENT_COLOR
 */
const CAIRO_CONTENT_COLOR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_CONTENT_ALPHA
 */
const CAIRO_CONTENT_ALPHA = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_CONTENT_COLOR_ALPHA
 */
const CAIRO_CONTENT_COLOR_ALPHA = UNKNOWN;

/* cairo.h: cairo_format_t */

/**
 * @var int
 * @cvalue CAIRO_FORMAT_INVALID
 */
const CAIRO_FORMAT_INVALID = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FORMAT_ARGB32
 */
const CAIRO_FORMAT_ARGB32 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FORMAT_RGB24
 */
const CAIRO_FORMAT_RGB24 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FORMAT_A8
 */
const CAIRO_FORMAT_A8 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FORMAT_A1
 */
const CAIRO_FORMAT_A1 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FORMAT_RGB16_565
 */
const CAIRO_FORMAT_RGB16_565 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FORMAT_RGB30
 */
const CAIRO_FORMAT_RGB30 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FORMAT_RGB96F
 */
const CAIRO_FORMAT_RGB96F = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FORMAT_RGBA128F
 */
const CAIRO_FORMAT_RGBA128F = UNKNOWN;

/* cairo.h: cairo_dither_t */

/**
 * @var int
 * @cvalue CAIRO_DITHER_NONE
 */
const CAIRO_DITHER_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DITHER_DEFAULT
 */
const CAIRO_DITHER_DEFAULT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DITHER_FAST
 */
const CAIRO_DITHER_FAST = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DITHER_GOOD
 */
const CAIRO_DITHER_GOOD = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DITHER_BEST
 */
const CAIRO_DITHER_BEST = UNKNOWN;

/* cairo.h: cairo_operator_t */

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_CLEAR
 */
const CAIRO_OPERATOR_CLEAR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_SOURCE
 */
const CAIRO_OPERATOR_SOURCE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_OVER
 */
const CAIRO_OPERATOR_OVER = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_IN
 */
const CAIRO_OPERATOR_IN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_OUT
 */
const CAIRO_OPERATOR_OUT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_ATOP
 */
const CAIRO_OPERATOR_ATOP = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_DEST
 */
const CAIRO_OPERATOR_DEST = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_DEST_OVER
 */
const CAIRO_OPERATOR_DEST_OVER = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_DEST_IN
 */
const CAIRO_OPERATOR_DEST_IN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_DEST_OUT
 */
const CAIRO_OPERATOR_DEST_OUT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_DEST_ATOP
 */
const CAIRO_OPERATOR_DEST_ATOP = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_XOR
 */
const CAIRO_OPERATOR_XOR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_ADD
 */
const CAIRO_OPERATOR_ADD = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_SATURATE
 */
const CAIRO_OPERATOR_SATURATE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_MULTIPLY
 */
const CAIRO_OPERATOR_MULTIPLY = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_SCREEN
 */
const CAIRO_OPERATOR_SCREEN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_OVERLAY
 */
const CAIRO_OPERATOR_OVERLAY = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_DARKEN
 */
const CAIRO_OPERATOR_DARKEN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_LIGHTEN
 */
const CAIRO_OPERATOR_LIGHTEN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_COLOR_DODGE
 */
const CAIRO_OPERATOR_COLOR_DODGE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_COLOR_BURN
 */
const CAIRO_OPERATOR_COLOR_BURN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_HARD_LIGHT
 */
const CAIRO_OPERATOR_HARD_LIGHT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_SOFT_LIGHT
 */
const CAIRO_OPERATOR_SOFT_LIGHT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_DIFFERENCE
 */
const CAIRO_OPERATOR_DIFFERENCE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_EXCLUSION
 */
const CAIRO_OPERATOR_EXCLUSION = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_HSL_HUE
 */
const CAIRO_OPERATOR_HSL_HUE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_HSL_SATURATION
 */
const CAIRO_OPERATOR_HSL_SATURATION = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_HSL_COLOR
 */
const CAIRO_OPERATOR_HSL_COLOR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_OPERATOR_HSL_LUMINOSITY
 */
const CAIRO_OPERATOR_HSL_LUMINOSITY = UNKNOWN;

/* cairo.h: cairo_antialias_t */

/**
 * @var int
 * @cvalue CAIRO_ANTIALIAS_DEFAULT
 */
const CAIRO_ANTIALIAS_DEFAULT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_ANTIALIAS_NONE
 */
const CAIRO_ANTIALIAS_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_ANTIALIAS_GRAY
 */
const CAIRO_ANTIALIAS_GRAY = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_ANTIALIAS_SUBPIXEL
 */
const CAIRO_ANTIALIAS_SUBPIXEL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_ANTIALIAS_FAST
 */
const CAIRO_ANTIALIAS_FAST = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_ANTIALIAS_GOOD
 */
const CAIRO_ANTIALIAS_GOOD = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_ANTIALIAS_BEST
 */
const CAIRO_ANTIALIAS_BEST = UNKNOWN;

/* cairo.h: cairo_fill_rule_t */

/**
 * @var int
 * @cvalue CAIRO_FILL_RULE_WINDING
 */
const CAIRO_FILL_RULE_WINDING = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FILL_RULE_EVEN_ODD
 */
const CAIRO_FILL_RULE_EVEN_ODD = UNKNOWN;

/* cairo.h: cairo_line_cap_t */

/**
 * @var int
 * @cvalue CAIRO_LINE_CAP_BUTT
 */
const CAIRO_LINE_CAP_BUTT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_LINE_CAP_ROUND
 */
const CAIRO_LINE_CAP_ROUND = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_LINE_CAP_SQUARE
 */
const CAIRO_LINE_CAP_SQUARE = UNKNOWN;

/* cairo.h: cairo_line_join_t */

/**
 * @var int
 * @cvalue CAIRO_LINE_JOIN_MITER
 */
const CAIRO_LINE_JOIN_MITER = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_LINE_JOIN_ROUND
 */
const CAIRO_LINE_JOIN_ROUND = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_LINE_JOIN_BEVEL
 */
const CAIRO_LINE_JOIN_BEVEL = UNKNOWN;

/* cairo.h: cairo_text_cluster_flags_t */

/**
 * @var int
 * @cvalue CAIRO_TEXT_CLUSTER_FLAG_BACKWARD
 */
const CAIRO_TEXT_CLUSTER_FLAG_BACKWARD = UNKNOWN;

/* cairo.h: cairo_font_slant_t */

/**
 * @var int
 * @cvalue CAIRO_FONT_SLANT_NORMAL
 */
const CAIRO_FONT_SLANT_NORMAL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FONT_SLANT_ITALIC
 */
const CAIRO_FONT_SLANT_ITALIC = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FONT_SLANT_OBLIQUE
 */
const CAIRO_FONT_SLANT_OBLIQUE = UNKNOWN;

/* cairo.h: cairo_font_weight_t */

/**
 * @var int
 * @cvalue CAIRO_FONT_WEIGHT_NORMAL
 */
const CAIRO_FONT_WEIGHT_NORMAL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FONT_WEIGHT_BOLD
 */
const CAIRO_FONT_WEIGHT_BOLD = UNKNOWN;

/* cairo.h: cairo_subpixel_order_t */

/**
 * @var int
 * @cvalue CAIRO_SUBPIXEL_ORDER_DEFAULT
 */
const CAIRO_SUBPIXEL_ORDER_DEFAULT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SUBPIXEL_ORDER_RGB
 */
const CAIRO_SUBPIXEL_ORDER_RGB = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SUBPIXEL_ORDER_BGR
 */
const CAIRO_SUBPIXEL_ORDER_BGR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SUBPIXEL_ORDER_VRGB
 */
const CAIRO_SUBPIXEL_ORDER_VRGB = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SUBPIXEL_ORDER_VBGR
 */
const CAIRO_SUBPIXEL_ORDER_VBGR = UNKNOWN;

/* cairo.h: cairo_hint_style_t */

/**
 * @var int
 * @cvalue CAIRO_HINT_STYLE_DEFAULT
 */
const CAIRO_HINT_STYLE_DEFAULT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_HINT_STYLE_NONE
 */
const CAIRO_HINT_STYLE_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_HINT_STYLE_SLIGHT
 */
const CAIRO_HINT_STYLE_SLIGHT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_HINT_STYLE_MEDIUM
 */
const CAIRO_HINT_STYLE_MEDIUM = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_HINT_STYLE_FULL
 */
const CAIRO_HINT_STYLE_FULL = UNKNOWN;

/* cairo.h: cairo_hint_metrics_t */

/**
 * @var int
 * @cvalue CAIRO_HINT_METRICS_DEFAULT
 */
const CAIRO_HINT_METRICS_DEFAULT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_HINT_METRICS_OFF
 */
const CAIRO_HINT_METRICS_OFF = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_HINT_METRICS_ON
 */
const CAIRO_HINT_METRICS_ON = UNKNOWN;

/* cairo.h: cairo_color_mode_t */

/**
 * @var int
 * @cvalue CAIRO_COLOR_MODE_DEFAULT
 */
const CAIRO_COLOR_MODE_DEFAULT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_COLOR_MODE_NO_COLOR
 */
const CAIRO_COLOR_MODE_NO_COLOR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_COLOR_MODE_COLOR
 */
const CAIRO_COLOR_MODE_COLOR = UNKNOWN;

/* cairo.h: cairo_font_type_t */

/**
 * @var int
 * @cvalue CAIRO_FONT_TYPE_TOY
 */
const CAIRO_FONT_TYPE_TOY = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FONT_TYPE_FT
 */
const CAIRO_FONT_TYPE_FT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FONT_TYPE_WIN32
 */
const CAIRO_FONT_TYPE_WIN32 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FONT_TYPE_QUARTZ
 */
const CAIRO_FONT_TYPE_QUARTZ = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FONT_TYPE_USER
 */
const CAIRO_FONT_TYPE_USER = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FONT_TYPE_DWRITE
 */
const CAIRO_FONT_TYPE_DWRITE = UNKNOWN;

/* cairo.h: cairo_path_data_type_t */

/**
 * @var int
 * @cvalue CAIRO_PATH_MOVE_TO
 */
const CAIRO_PATH_MOVE_TO = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PATH_LINE_TO
 */
const CAIRO_PATH_LINE_TO = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PATH_CURVE_TO
 */
const CAIRO_PATH_CURVE_TO = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PATH_CLOSE_PATH
 */
const CAIRO_PATH_CLOSE_PATH = UNKNOWN;

/* cairo.h: cairo_device_type_t */

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_DRM
 */
const CAIRO_DEVICE_TYPE_DRM = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_GL
 */
const CAIRO_DEVICE_TYPE_GL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_SCRIPT
 */
const CAIRO_DEVICE_TYPE_SCRIPT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_XCB
 */
const CAIRO_DEVICE_TYPE_XCB = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_XLIB
 */
const CAIRO_DEVICE_TYPE_XLIB = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_XML
 */
const CAIRO_DEVICE_TYPE_XML = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_COGL
 */
const CAIRO_DEVICE_TYPE_COGL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_WIN32
 */
const CAIRO_DEVICE_TYPE_WIN32 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_DEVICE_TYPE_INVALID
 */
const CAIRO_DEVICE_TYPE_INVALID = UNKNOWN;

/* cairo.h: cairo_surface_observer_mode_t */

/**
 * @var int
 * @cvalue CAIRO_SURFACE_OBSERVER_NORMAL
 */
const CAIRO_SURFACE_OBSERVER_NORMAL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_OBSERVER_RECORD_OPERATIONS
 */
const CAIRO_SURFACE_OBSERVER_RECORD_OPERATIONS = UNKNOWN;

/* cairo.h: cairo_surface_type_t */

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_IMAGE
 */
const CAIRO_SURFACE_TYPE_IMAGE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_PDF
 */
const CAIRO_SURFACE_TYPE_PDF = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_PS
 */
const CAIRO_SURFACE_TYPE_PS = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_XLIB
 */
const CAIRO_SURFACE_TYPE_XLIB = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_XCB
 */
const CAIRO_SURFACE_TYPE_XCB = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_GLITZ
 */
const CAIRO_SURFACE_TYPE_GLITZ = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_QUARTZ
 */
const CAIRO_SURFACE_TYPE_QUARTZ = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_WIN32
 */
const CAIRO_SURFACE_TYPE_WIN32 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_BEOS
 */
const CAIRO_SURFACE_TYPE_BEOS = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_DIRECTFB
 */
const CAIRO_SURFACE_TYPE_DIRECTFB = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_SVG
 */
const CAIRO_SURFACE_TYPE_SVG = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_OS2
 */
const CAIRO_SURFACE_TYPE_OS2 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_WIN32_PRINTING
 */
const CAIRO_SURFACE_TYPE_WIN32_PRINTING = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_QUARTZ_IMAGE
 */
const CAIRO_SURFACE_TYPE_QUARTZ_IMAGE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_SCRIPT
 */
const CAIRO_SURFACE_TYPE_SCRIPT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_QT
 */
const CAIRO_SURFACE_TYPE_QT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_RECORDING
 */
const CAIRO_SURFACE_TYPE_RECORDING = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_VG
 */
const CAIRO_SURFACE_TYPE_VG = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_GL
 */
const CAIRO_SURFACE_TYPE_GL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_DRM
 */
const CAIRO_SURFACE_TYPE_DRM = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_TEE
 */
const CAIRO_SURFACE_TYPE_TEE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_XML
 */
const CAIRO_SURFACE_TYPE_XML = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_SKIA
 */
const CAIRO_SURFACE_TYPE_SKIA = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_SUBSURFACE
 */
const CAIRO_SURFACE_TYPE_SUBSURFACE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SURFACE_TYPE_COGL
 */
const CAIRO_SURFACE_TYPE_COGL = UNKNOWN;

/* cairo.h: cairo_pattern_type_t */

/**
 * @var int
 * @cvalue CAIRO_PATTERN_TYPE_SOLID
 */
const CAIRO_PATTERN_TYPE_SOLID = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PATTERN_TYPE_SURFACE
 */
const CAIRO_PATTERN_TYPE_SURFACE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PATTERN_TYPE_LINEAR
 */
const CAIRO_PATTERN_TYPE_LINEAR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PATTERN_TYPE_RADIAL
 */
const CAIRO_PATTERN_TYPE_RADIAL = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PATTERN_TYPE_MESH
 */
const CAIRO_PATTERN_TYPE_MESH = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PATTERN_TYPE_RASTER_SOURCE
 */
const CAIRO_PATTERN_TYPE_RASTER_SOURCE = UNKNOWN;

/* cairo.h: cairo_extend_t */

/**
 * @var int
 * @cvalue CAIRO_EXTEND_NONE
 */
const CAIRO_EXTEND_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_EXTEND_REPEAT
 */
const CAIRO_EXTEND_REPEAT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_EXTEND_REFLECT
 */
const CAIRO_EXTEND_REFLECT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_EXTEND_PAD
 */
const CAIRO_EXTEND_PAD = UNKNOWN;

/* cairo.h: cairo_filter_t */

/**
 * @var int
 * @cvalue CAIRO_FILTER_FAST
 */
const CAIRO_FILTER_FAST = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FILTER_GOOD
 */
const CAIRO_FILTER_GOOD = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FILTER_BEST
 */
const CAIRO_FILTER_BEST = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FILTER_NEAREST
 */
const CAIRO_FILTER_NEAREST = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FILTER_BILINEAR
 */
const CAIRO_FILTER_BILINEAR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FILTER_GAUSSIAN
 */
const CAIRO_FILTER_GAUSSIAN = UNKNOWN;

/* cairo.h: cairo_region_overlap_t */

/**
 * @var int
 * @cvalue CAIRO_REGION_OVERLAP_IN
 */
const CAIRO_REGION_OVERLAP_IN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_REGION_OVERLAP_OUT
 */
const CAIRO_REGION_OVERLAP_OUT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_REGION_OVERLAP_PART
 */
const CAIRO_REGION_OVERLAP_PART = UNKNOWN;

/* cairo-pdf.h: cairo_pdf_version_t */

/**
 * @var int
 * @cvalue CAIRO_PDF_VERSION_1_4
 */
const CAIRO_PDF_VERSION_1_4 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_VERSION_1_5
 */
const CAIRO_PDF_VERSION_1_5 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_VERSION_1_6
 */
const CAIRO_PDF_VERSION_1_6 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_VERSION_1_7
 */
const CAIRO_PDF_VERSION_1_7 = UNKNOWN;

/* cairo-pdf.h: cairo_pdf_outline_flags_t */

/**
 * @var int
 * @cvalue CAIRO_PDF_OUTLINE_FLAG_OPEN
 */
const CAIRO_PDF_OUTLINE_FLAG_OPEN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_OUTLINE_FLAG_BOLD
 */
const CAIRO_PDF_OUTLINE_FLAG_BOLD = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_OUTLINE_FLAG_ITALIC
 */
const CAIRO_PDF_OUTLINE_FLAG_ITALIC = UNKNOWN;

/* cairo-pdf.h: cairo_pdf_metadata_t */

/**
 * @var int
 * @cvalue CAIRO_PDF_METADATA_TITLE
 */
const CAIRO_PDF_METADATA_TITLE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_METADATA_AUTHOR
 */
const CAIRO_PDF_METADATA_AUTHOR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_METADATA_SUBJECT
 */
const CAIRO_PDF_METADATA_SUBJECT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_METADATA_KEYWORDS
 */
const CAIRO_PDF_METADATA_KEYWORDS = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_METADATA_CREATOR
 */
const CAIRO_PDF_METADATA_CREATOR = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_METADATA_CREATE_DATE
 */
const CAIRO_PDF_METADATA_CREATE_DATE = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PDF_METADATA_MOD_DATE
 */
const CAIRO_PDF_METADATA_MOD_DATE = UNKNOWN;

/* cairo-ps.h: cairo_ps_level_t */

/**
 * @var int
 * @cvalue CAIRO_PS_LEVEL_2
 */
const CAIRO_PS_LEVEL_2 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_PS_LEVEL_3
 */
const CAIRO_PS_LEVEL_3 = UNKNOWN;

/* cairo-svg.h: cairo_svg_version_t */

/**
 * @var int
 * @cvalue CAIRO_SVG_VERSION_1_1
 */
const CAIRO_SVG_VERSION_1_1 = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_VERSION_1_2
 */
const CAIRO_SVG_VERSION_1_2 = UNKNOWN;

/* cairo-svg.h: cairo_svg_unit_t */

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_USER
 */
const CAIRO_SVG_UNIT_USER = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_EM
 */
const CAIRO_SVG_UNIT_EM = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_EX
 */
const CAIRO_SVG_UNIT_EX = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_PX
 */
const CAIRO_SVG_UNIT_PX = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_IN
 */
const CAIRO_SVG_UNIT_IN = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_CM
 */
const CAIRO_SVG_UNIT_CM = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_MM
 */
const CAIRO_SVG_UNIT_MM = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_PT
 */
const CAIRO_SVG_UNIT_PT = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_PC
 */
const CAIRO_SVG_UNIT_PC = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SVG_UNIT_PERCENT
 */
const CAIRO_SVG_UNIT_PERCENT = UNKNOWN;

/* cairo-script.h: cairo_script_mode_t */

/**
 * @var int
 * @cvalue CAIRO_SCRIPT_MODE_ASCII
 */
const CAIRO_SCRIPT_MODE_ASCII = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_SCRIPT_MODE_BINARY
 */
const CAIRO_SCRIPT_MODE_BINARY = UNKNOWN;

/* cairo-ft.h: cairo_ft_synthesize_t */

/**
 * @var int
 * @cvalue CAIRO_FT_SYNTHESIZE_BOLD
 */
const CAIRO_FT_SYNTHESIZE_BOLD = UNKNOWN;

/**
 * @var int
 * @cvalue CAIRO_FT_SYNTHESIZE_OBLIQUE
 */
const CAIRO_FT_SYNTHESIZE_OBLIQUE = UNKNOWN;

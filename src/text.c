/* cairo.h: text, glyphs, font options, font faces, scaled fonts, toy and user fonts. */

#include "runtime.h"
#include "../stubs/cairo_text_arginfo.h"

/* PHP lists of the glyphs and clusters cairo wrote into native arrays. */
static void glyphs_out(zval *rv, const cairo_glyph_t *glyphs, int count)
{
	array_init_size(rv, count > 0 ? (uint32_t) count : 0);
	for (int i = 0; glyphs != NULL && i < count; i++) {
		zval g;

		object_init_ex(&g, phpcairo_ce_cairo_glyph_t);
		zend_update_property_long(phpcairo_ce_cairo_glyph_t, Z_OBJ(g), ZEND_STRL("index"), (zend_long) glyphs[i].index);
		zend_update_property_double(phpcairo_ce_cairo_glyph_t, Z_OBJ(g), ZEND_STRL("x"), glyphs[i].x);
		zend_update_property_double(phpcairo_ce_cairo_glyph_t, Z_OBJ(g), ZEND_STRL("y"), glyphs[i].y);
		add_next_index_zval(rv, &g);
	}
}

static void clusters_out(zval *rv, const cairo_text_cluster_t *clusters, int count)
{
	array_init_size(rv, count > 0 ? (uint32_t) count : 0);
	for (int i = 0; clusters != NULL && i < count; i++) {
		zval c;

		object_init_ex(&c, phpcairo_ce_cairo_text_cluster_t);
		zend_update_property_long(phpcairo_ce_cairo_text_cluster_t, Z_OBJ(c), ZEND_STRL("num_bytes"), clusters[i].num_bytes);
		zend_update_property_long(phpcairo_ce_cairo_text_cluster_t, Z_OBJ(c), ZEND_STRL("num_glyphs"), clusters[i].num_glyphs);
		add_next_index_zval(rv, &c);
	}
}

ZEND_FUNCTION(cairo_font_options_create)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpcairo_record(return_value, cairo_font_options_create(), phpcairo_ce_cairo_font_options_t, true);
}

ZEND_FUNCTION(cairo_font_options_copy)
{
	zval *z_original;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_original, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_record(return_value, cairo_font_options_copy(phpcairo_ptr(z_original)), phpcairo_ce_cairo_font_options_t, true);
}

ZEND_FUNCTION(cairo_font_options_destroy)
{
	zval *z_options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_options);
}

ZEND_FUNCTION(cairo_font_face_destroy)
{
	zval *z_font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_font_face);
}

ZEND_FUNCTION(cairo_scaled_font_destroy)
{
	zval *z_scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	phpcairo_destroy(z_scaled_font);
}

ZEND_FUNCTION(cairo_font_face_set_user_data)
{
	zval *z_font_face, *key, *user_data;
	zend_fcall_info destroy = empty_fcall_info;
	zend_fcall_info_cache destroy_cache = empty_fcall_info_cache;
	cairo_font_face_t *font_face;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
		Z_PARAM_ZVAL(user_data)
		Z_PARAM_FUNC_OR_NULL(destroy, destroy_cache)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_user_data_rec(key, user_data, &destroy);
	RETURN_LONG(phpcairo_user_data_status(cairo_font_face_set_user_data(font_face, phpcairo_user_data_key(key), rec, phpcairo_user_data_destroy(rec)), rec));
}

ZEND_FUNCTION(cairo_font_face_get_user_data)
{
	zval *z_font_face, *key;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_user_data_value(return_value, cairo_font_face_get_user_data(font_face, phpcairo_user_data_key(key)));
}

ZEND_FUNCTION(cairo_scaled_font_set_user_data)
{
	zval *z_scaled_font, *key, *user_data;
	zend_fcall_info destroy = empty_fcall_info;
	zend_fcall_info_cache destroy_cache = empty_fcall_info_cache;
	cairo_scaled_font_t *scaled_font;
	phpcairo_rec *rec;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
		Z_PARAM_ZVAL(user_data)
		Z_PARAM_FUNC_OR_NULL(destroy, destroy_cache)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	rec = phpcairo_user_data_rec(key, user_data, &destroy);
	RETURN_LONG(phpcairo_user_data_status(cairo_scaled_font_set_user_data(scaled_font, phpcairo_user_data_key(key), rec, phpcairo_user_data_destroy(rec)), rec));
}

ZEND_FUNCTION(cairo_scaled_font_get_user_data)
{
	zval *z_scaled_font, *key;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_OBJECT_OF_CLASS(key, phpcairo_ce_cairo_user_data_key_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	phpcairo_user_data_value(return_value, cairo_scaled_font_get_user_data(scaled_font, phpcairo_user_data_key(key)));
}

ZEND_FUNCTION(cairo_glyph_allocate)
{
	zend_long num_glyphs;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(num_glyphs)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG((zend_long) (uintptr_t) cairo_glyph_allocate((int) num_glyphs));
}

ZEND_FUNCTION(cairo_glyph_free)
{
	zend_long glyphs;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(glyphs)
	ZEND_PARSE_PARAMETERS_END();

	cairo_glyph_free((cairo_glyph_t *) (uintptr_t) glyphs);
}

ZEND_FUNCTION(cairo_text_cluster_allocate)
{
	zend_long num_clusters;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(num_clusters)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG((zend_long) (uintptr_t) cairo_text_cluster_allocate((int) num_clusters));
}

ZEND_FUNCTION(cairo_text_cluster_free)
{
	zend_long clusters;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(clusters)
	ZEND_PARSE_PARAMETERS_END();

	cairo_text_cluster_free((cairo_text_cluster_t *) (uintptr_t) clusters);
}

ZEND_FUNCTION(cairo_show_glyphs)
{
	zval *z_cr, *z_glyphs;
	zend_long num_glyphs;
	cairo_t *cr;
	cairo_glyph_t *glyphs;
	bool owned;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_glyphs)
		Z_PARAM_LONG(num_glyphs)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if ((cr == NULL && EG(exception) != NULL) || !phpcairo_glyphs_in(z_glyphs, (int) num_glyphs, 2, &glyphs, &owned)) {
		RETURN_THROWS();
	}
	cairo_show_glyphs(cr, glyphs, (int) num_glyphs);
	if (owned) {
		efree(glyphs);
	}
}

ZEND_FUNCTION(cairo_show_text_glyphs)
{
	zval *z_cr, *z_glyphs, *z_clusters;
	zend_string *utf8 = NULL;
	zend_long utf8_len, num_glyphs, num_clusters, cluster_flags;
	cairo_t *cr;
	cairo_glyph_t *glyphs = NULL;
	cairo_text_cluster_t *clusters = NULL;
	bool glyphs_owned = false, clusters_owned = false;
	char *pad = NULL;

	ZEND_PARSE_PARAMETERS_START(8, 8)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_STR_OR_NULL(utf8)
		Z_PARAM_LONG(utf8_len)
		Z_PARAM_ZVAL(z_glyphs)
		Z_PARAM_LONG(num_glyphs)
		Z_PARAM_ZVAL(z_clusters)
		Z_PARAM_LONG(num_clusters)
		Z_PARAM_LONG(cluster_flags)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if ((cr == NULL && EG(exception) != NULL) || !phpcairo_glyphs_in(z_glyphs, (int) num_glyphs, 4, &glyphs, &glyphs_owned)) {
		RETURN_THROWS();
	}
	if (!phpcairo_clusters_in(z_clusters, (int) num_clusters, 6, &clusters, &clusters_owned)) {
		if (glyphs_owned) {
			efree(glyphs);
		}
		RETURN_THROWS();
	}
	cairo_show_text_glyphs(cr, utf8 != NULL ? phpcairo_bytes_in(utf8, (int) utf8_len, &pad) : NULL, (int) utf8_len,
		glyphs, (int) num_glyphs, clusters, (int) num_clusters, (cairo_text_cluster_flags_t) cluster_flags);
	if (pad != NULL) {
		efree(pad);
	}
	if (glyphs_owned) {
		efree(glyphs);
	}
	if (clusters_owned) {
		efree(clusters);
	}
}

ZEND_FUNCTION(cairo_glyph_path)
{
	zval *z_cr, *z_glyphs;
	zend_long num_glyphs;
	cairo_t *cr;
	cairo_glyph_t *glyphs;
	bool owned;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_glyphs)
		Z_PARAM_LONG(num_glyphs)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if ((cr == NULL && EG(exception) != NULL) || !phpcairo_glyphs_in(z_glyphs, (int) num_glyphs, 2, &glyphs, &owned)) {
		RETURN_THROWS();
	}
	cairo_glyph_path(cr, glyphs, (int) num_glyphs);
	if (owned) {
		efree(glyphs);
	}
}

ZEND_FUNCTION(cairo_glyph_extents)
{
	zval *z_cr, *z_glyphs, *z_extents;
	zend_long num_glyphs;
	cairo_t *cr;
	cairo_glyph_t *glyphs;
	cairo_text_extents_t extents;
	bool owned;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_ZVAL(z_glyphs)
		Z_PARAM_LONG(num_glyphs)
		Z_PARAM_OBJECT_OF_CLASS(z_extents, phpcairo_ce_cairo_text_extents_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if ((cr == NULL && EG(exception) != NULL) || !phpcairo_text_extents_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	if (!phpcairo_glyphs_in(z_glyphs, (int) num_glyphs, 2, &glyphs, &owned)) {
		RETURN_THROWS();
	}
	cairo_glyph_extents(cr, glyphs, (int) num_glyphs, &extents);
	if (owned) {
		efree(glyphs);
	}
	phpcairo_text_extents_out(z_extents, &extents);
}

ZEND_FUNCTION(cairo_scaled_font_glyph_extents)
{
	zval *z_scaled_font, *z_glyphs, *z_extents;
	zend_long num_glyphs;
	cairo_scaled_font_t *scaled_font;
	cairo_glyph_t *glyphs;
	cairo_text_extents_t extents;
	bool owned;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_ZVAL(z_glyphs)
		Z_PARAM_LONG(num_glyphs)
		Z_PARAM_OBJECT_OF_CLASS(z_extents, phpcairo_ce_cairo_text_extents_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if ((scaled_font == NULL && EG(exception) != NULL) || !phpcairo_text_extents_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	if (!phpcairo_glyphs_in(z_glyphs, (int) num_glyphs, 2, &glyphs, &owned)) {
		RETURN_THROWS();
	}
	cairo_scaled_font_glyph_extents(scaled_font, glyphs, (int) num_glyphs, &extents);
	if (owned) {
		efree(glyphs);
	}
	phpcairo_text_extents_out(z_extents, &extents);
}

ZEND_FUNCTION(cairo_scaled_font_text_to_glyphs)
{
	zval *z_scaled_font, *z_glyphs, *z_num_glyphs, *z_clusters, *z_num_clusters, *z_cluster_flags;
	zend_string *utf8 = NULL;
	zend_long utf8_len;
	double x, y;
	cairo_scaled_font_t *scaled_font;
	cairo_glyph_t *glyphs = NULL;
	cairo_text_cluster_t *clusters = NULL;
	int num_glyphs = 0, num_clusters = 0;
	cairo_text_cluster_flags_t cluster_flags = 0;
	cairo_status_t status;
	char *pad = NULL;
	zval list;

	ZEND_PARSE_PARAMETERS_START(10, 10)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
		Z_PARAM_STR_OR_NULL(utf8)
		Z_PARAM_LONG(utf8_len)
		Z_PARAM_ZVAL(z_glyphs)
		Z_PARAM_ZVAL(z_num_glyphs)
		Z_PARAM_ZVAL(z_clusters)
		Z_PARAM_ZVAL(z_num_clusters)
		Z_PARAM_ZVAL(z_cluster_flags)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	/* cairo allocates both arrays (*glyphs and *clusters NULL); they come back as lists and are freed here. */
	status = cairo_scaled_font_text_to_glyphs(scaled_font, x, y, utf8 != NULL ? phpcairo_bytes_in(utf8, (int) utf8_len, &pad) : NULL, (int) utf8_len,
		&glyphs, &num_glyphs, &clusters, &num_clusters, &cluster_flags);
	if (pad != NULL) {
		efree(pad);
	}
	glyphs_out(&list, glyphs, num_glyphs);
	ZEND_TRY_ASSIGN_REF_ARR(z_glyphs, Z_ARR(list));
	phpcairo_set_long(z_num_glyphs, num_glyphs);
	clusters_out(&list, clusters, num_clusters);
	ZEND_TRY_ASSIGN_REF_ARR(z_clusters, Z_ARR(list));
	phpcairo_set_long(z_num_clusters, num_clusters);
	phpcairo_set_long(z_cluster_flags, cluster_flags);
	cairo_glyph_free(glyphs);
	cairo_text_cluster_free(clusters);
	RETURN_LONG(status);
}

/* ---- user fonts ---- */

/* The PHP callable of each user-font callback: user data of the font face under these keys. */
static const cairo_user_data_key_t user_font_init_key;
static const cairo_user_data_key_t user_font_render_key;
static const cairo_user_data_key_t user_font_render_color_key;
static const cairo_user_data_key_t user_font_text_to_glyphs_key;
static const cairo_user_data_key_t user_font_unicode_to_glyph_key;

static phpcairo_rec *user_font_rec(cairo_scaled_font_t *scaled_font, const cairo_user_data_key_t *key)
{
	return cairo_font_face_get_user_data(cairo_scaled_font_get_font_face(scaled_font), key);
}

static cairo_status_t user_font_init(cairo_scaled_font_t *scaled_font, cairo_t *cr, cairo_font_extents_t *extents)
{
	phpcairo_rec *rec = user_font_rec(scaled_font, &user_font_init_key);
	cairo_status_t status = CAIRO_STATUS_USER_FONT_ERROR;
	zval args[3], rv;

	if (!phpcairo_rec_here(rec)) {
		return CAIRO_STATUS_USER_FONT_ERROR;
	}
	phpcairo_scoped(&args[0], scaled_font, phpcairo_ce_cairo_scaled_font_t);
	phpcairo_scoped(&args[1], cr, phpcairo_ce_cairo_t);
	phpcairo_font_extents_new(&args[2], extents);
	if (phpcairo_call(rec, &rec->v[0], &rv, 3, args)) {
		status = (cairo_status_t) zval_get_long(&rv);
		zval_ptr_dtor(&rv);
		if (!phpcairo_font_extents_in(&args[2], extents)) {
			status = CAIRO_STATUS_USER_FONT_ERROR;
		}
	}
	phpcairo_unscope(&args[0]);
	phpcairo_unscope(&args[1]);
	zval_ptr_dtor(&args[2]);
	return status;
}

static cairo_status_t user_font_render(const cairo_user_data_key_t *key, cairo_scaled_font_t *scaled_font, unsigned long glyph, cairo_t *cr, cairo_text_extents_t *extents)
{
	phpcairo_rec *rec = user_font_rec(scaled_font, key);
	cairo_status_t status = CAIRO_STATUS_USER_FONT_ERROR;
	zval args[4], rv;

	if (!phpcairo_rec_here(rec)) {
		return CAIRO_STATUS_USER_FONT_ERROR;
	}
	phpcairo_scoped(&args[0], scaled_font, phpcairo_ce_cairo_scaled_font_t);
	ZVAL_LONG(&args[1], (zend_long) glyph);
	phpcairo_scoped(&args[2], cr, phpcairo_ce_cairo_t);
	phpcairo_text_extents_new(&args[3], extents);
	if (phpcairo_call(rec, &rec->v[0], &rv, 4, args)) {
		status = (cairo_status_t) zval_get_long(&rv);
		zval_ptr_dtor(&rv);
		if (!phpcairo_text_extents_in(&args[3], extents)) {
			status = CAIRO_STATUS_USER_FONT_ERROR;
		}
	}
	phpcairo_unscope(&args[0]);
	phpcairo_unscope(&args[2]);
	zval_ptr_dtor(&args[3]);
	return status;
}

static cairo_status_t user_font_render_glyph(cairo_scaled_font_t *scaled_font, unsigned long glyph, cairo_t *cr, cairo_text_extents_t *extents)
{
	return user_font_render(&user_font_render_key, scaled_font, glyph, cr, extents);
}

static cairo_status_t user_font_render_color_glyph(cairo_scaled_font_t *scaled_font, unsigned long glyph, cairo_t *cr, cairo_text_extents_t *extents)
{
	return user_font_render(&user_font_render_color_key, scaled_font, glyph, cr, extents);
}

/* Copies a PHP list into the array cairo gave (capacity *num) or one cairo_glyph_allocate() makes. */
static bool user_font_glyphs_back(zval *list, int count, cairo_glyph_t **glyphs, int capacity)
{
	cairo_glyph_t *copy;
	bool owned;
	zval arr;

	if (count <= 0) {
		return true;
	}
	if (Z_TYPE_P(list) != IS_ARRAY && Z_TYPE_P(list) != IS_LONG) {
		ZVAL_EMPTY_ARRAY(&arr);
		list = &arr;
	}
	if (!phpcairo_glyphs_in(list, count, 4, &copy, &owned)) {
		return false;
	}
	if (count > capacity || *glyphs == NULL) {
		*glyphs = cairo_glyph_allocate(count);
		if (*glyphs == NULL) {
			if (owned) {
				efree(copy);
			}
			return false;
		}
	}
	memcpy(*glyphs, copy, (size_t) count * sizeof(cairo_glyph_t));
	if (owned) {
		efree(copy);
	}
	return true;
}

static bool user_font_clusters_back(zval *list, int count, cairo_text_cluster_t **clusters, int capacity)
{
	cairo_text_cluster_t *copy;
	bool owned;
	zval arr;

	if (count <= 0) {
		return true;
	}
	if (Z_TYPE_P(list) != IS_ARRAY && Z_TYPE_P(list) != IS_LONG) {
		ZVAL_EMPTY_ARRAY(&arr);
		list = &arr;
	}
	if (!phpcairo_clusters_in(list, count, 6, &copy, &owned)) {
		return false;
	}
	if (count > capacity || *clusters == NULL) {
		*clusters = cairo_text_cluster_allocate(count);
		if (*clusters == NULL) {
			if (owned) {
				efree(copy);
			}
			return false;
		}
	}
	memcpy(*clusters, copy, (size_t) count * sizeof(cairo_text_cluster_t));
	if (owned) {
		efree(copy);
	}
	return true;
}

static cairo_status_t user_font_text_to_glyphs(cairo_scaled_font_t *scaled_font, const char *utf8, int utf8_len,
	cairo_glyph_t **glyphs, int *num_glyphs, cairo_text_cluster_t **clusters, int *num_clusters, cairo_text_cluster_flags_t *cluster_flags)
{
	phpcairo_rec *rec = user_font_rec(scaled_font, &user_font_text_to_glyphs_key);
	cairo_status_t status = CAIRO_STATUS_USER_FONT_ERROR;
	int glyph_capacity = *num_glyphs, cluster_capacity = clusters != NULL ? *num_clusters : 0;
	zval args[8], rv;

	if (!phpcairo_rec_here(rec)) {
		return CAIRO_STATUS_USER_FONT_ERROR;
	}
	phpcairo_scoped(&args[0], scaled_font, phpcairo_ce_cairo_scaled_font_t);
	ZVAL_STRINGL(&args[1], utf8, utf8_len >= 0 ? (size_t) utf8_len : strlen(utf8));
	ZVAL_LONG(&args[2], utf8_len);
	ZVAL_NEW_REF(&args[3], &EG(uninitialized_zval));
	array_init(Z_REFVAL(args[3]));
	ZVAL_NEW_REF(&args[4], &EG(uninitialized_zval));
	ZVAL_LONG(Z_REFVAL(args[4]), *num_glyphs);
	ZVAL_NEW_REF(&args[5], &EG(uninitialized_zval));
	ZVAL_NEW_REF(&args[6], &EG(uninitialized_zval));
	ZVAL_NEW_REF(&args[7], &EG(uninitialized_zval));
	/* cairo asks for no clusters with NULL pointers: the callable gets null for all three. */
	if (clusters != NULL) {
		array_init(Z_REFVAL(args[5]));
		ZVAL_LONG(Z_REFVAL(args[6]), *num_clusters);
		ZVAL_LONG(Z_REFVAL(args[7]), *cluster_flags);
	}
	if (phpcairo_call(rec, &rec->v[0], &rv, 8, args)) {
		status = (cairo_status_t) zval_get_long(&rv);
		zval_ptr_dtor(&rv);
		if (status == CAIRO_STATUS_SUCCESS) {
			int n = (int) zval_get_long(Z_REFVAL(args[4]));

			/* A negative count tells cairo to map unicode itself (cairo-user-font.c _cairo_user_text_to_glyphs). */
			if (n >= 0 && !user_font_glyphs_back(Z_REFVAL(args[3]), n, glyphs, glyph_capacity)) {
				status = EG(exception) != NULL ? CAIRO_STATUS_USER_FONT_ERROR : CAIRO_STATUS_NO_MEMORY;
			}
			*num_glyphs = n;
			if (status == CAIRO_STATUS_SUCCESS && clusters != NULL) {
				int c = (int) zval_get_long(Z_REFVAL(args[6]));

				if (c >= 0 && !user_font_clusters_back(Z_REFVAL(args[5]), c, clusters, cluster_capacity)) {
					status = EG(exception) != NULL ? CAIRO_STATUS_USER_FONT_ERROR : CAIRO_STATUS_NO_MEMORY;
				}
				*num_clusters = c;
				*cluster_flags = (cairo_text_cluster_flags_t) zval_get_long(Z_REFVAL(args[7]));
			}
		}
	}
	phpcairo_unscope(&args[0]);
	for (int i = 1; i < 8; i++) {
		zval_ptr_dtor(&args[i]);
	}
	return status;
}

static cairo_status_t user_font_unicode_to_glyph(cairo_scaled_font_t *scaled_font, unsigned long unicode, unsigned long *glyph_index)
{
	phpcairo_rec *rec = user_font_rec(scaled_font, &user_font_unicode_to_glyph_key);
	cairo_status_t status = CAIRO_STATUS_USER_FONT_ERROR;
	zval args[3], rv;

	if (!phpcairo_rec_here(rec)) {
		return CAIRO_STATUS_USER_FONT_ERROR;
	}
	phpcairo_scoped(&args[0], scaled_font, phpcairo_ce_cairo_scaled_font_t);
	ZVAL_LONG(&args[1], (zend_long) unicode);
	ZVAL_NEW_REF(&args[2], &EG(uninitialized_zval));
	ZVAL_LONG(Z_REFVAL(args[2]), (zend_long) *glyph_index);
	if (phpcairo_call(rec, &rec->v[0], &rv, 3, args)) {
		status = (cairo_status_t) zval_get_long(&rv);
		zval_ptr_dtor(&rv);
		*glyph_index = (unsigned long) zval_get_long(Z_REFVAL(args[2]));
	}
	phpcairo_unscope(&args[0]);
	zval_ptr_dtor(&args[2]);
	return status;
}

/*
 * After a cairo_user_font_face_set_*_func() call: the callable is kept as user data of the face when cairo took
 * the function (the face had no error before and has none after: cairo-user-font.c sets one when it refuses),
 * and the data is removed when the function is NULL.
 */
static void user_font_keep(cairo_font_face_t *font_face, const cairo_user_data_key_t *key, cairo_status_t before, zend_fcall_info *fci)
{
	phpcairo_rec *rec = NULL;

	if (before != CAIRO_STATUS_SUCCESS || cairo_font_face_status(font_face) != CAIRO_STATUS_SUCCESS) {
		return;
	}
	if (ZEND_FCI_INITIALIZED(*fci)) {
		rec = phpcairo_rec_new();
		ZVAL_COPY(&rec->v[0], &fci->function_name);
	}
	if (cairo_font_face_set_user_data(font_face, key, rec, rec != NULL ? phpcairo_rec_free : NULL) != CAIRO_STATUS_SUCCESS && rec != NULL) {
		phpcairo_rec_free(rec);
	}
}

/* rv = the callable kept for a function cairo reports as the binding's trampoline, or null. */
static void user_font_callable(zval *return_value, cairo_font_face_t *font_face, const cairo_user_data_key_t *key, bool ours)
{
	phpcairo_rec *rec;

	if (!ours) {
		RETURN_NULL();
	}
	rec = cairo_font_face_get_user_data(font_face, key);
	if (!phpcairo_rec_here(rec)) {
		RETURN_NULL();
	}
	RETURN_COPY(&rec->v[0]);
}

ZEND_FUNCTION(cairo_user_font_face_create)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpcairo_adopt(return_value, cairo_user_font_face_create(), phpcairo_ce_cairo_font_face_t);
}

ZEND_FUNCTION(cairo_user_font_face_set_init_func)
{
	zval *z_font_face;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	cairo_font_face_t *font_face;
	cairo_status_t before;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	before = cairo_font_face_status(font_face);
	cairo_user_font_face_set_init_func(font_face, ZEND_FCI_INITIALIZED(fci) ? user_font_init : NULL);
	user_font_keep(font_face, &user_font_init_key, before, &fci);
}

ZEND_FUNCTION(cairo_user_font_face_set_render_glyph_func)
{
	zval *z_font_face;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	cairo_font_face_t *font_face;
	cairo_status_t before;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	before = cairo_font_face_status(font_face);
	cairo_user_font_face_set_render_glyph_func(font_face, ZEND_FCI_INITIALIZED(fci) ? user_font_render_glyph : NULL);
	user_font_keep(font_face, &user_font_render_key, before, &fci);
}

ZEND_FUNCTION(cairo_user_font_face_set_render_color_glyph_func)
{
	zval *z_font_face;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	cairo_font_face_t *font_face;
	cairo_status_t before;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	before = cairo_font_face_status(font_face);
	cairo_user_font_face_set_render_color_glyph_func(font_face, ZEND_FCI_INITIALIZED(fci) ? user_font_render_color_glyph : NULL);
	user_font_keep(font_face, &user_font_render_color_key, before, &fci);
}

ZEND_FUNCTION(cairo_user_font_face_set_text_to_glyphs_func)
{
	zval *z_font_face;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	cairo_font_face_t *font_face;
	cairo_status_t before;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	before = cairo_font_face_status(font_face);
	cairo_user_font_face_set_text_to_glyphs_func(font_face, ZEND_FCI_INITIALIZED(fci) ? user_font_text_to_glyphs : NULL);
	user_font_keep(font_face, &user_font_text_to_glyphs_key, before, &fci);
}

ZEND_FUNCTION(cairo_user_font_face_set_unicode_to_glyph_func)
{
	zval *z_font_face;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	cairo_font_face_t *font_face;
	cairo_status_t before;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	before = cairo_font_face_status(font_face);
	cairo_user_font_face_set_unicode_to_glyph_func(font_face, ZEND_FCI_INITIALIZED(fci) ? user_font_unicode_to_glyph : NULL);
	user_font_keep(font_face, &user_font_unicode_to_glyph_key, before, &fci);
}

ZEND_FUNCTION(cairo_user_font_face_get_init_func)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	user_font_callable(return_value, font_face, &user_font_init_key, cairo_user_font_face_get_init_func(font_face) == user_font_init);
}

ZEND_FUNCTION(cairo_user_font_face_get_render_glyph_func)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	user_font_callable(return_value, font_face, &user_font_render_key, cairo_user_font_face_get_render_glyph_func(font_face) == user_font_render_glyph);
}

ZEND_FUNCTION(cairo_user_font_face_get_render_color_glyph_func)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	user_font_callable(return_value, font_face, &user_font_render_color_key, cairo_user_font_face_get_render_color_glyph_func(font_face) == user_font_render_color_glyph);
}

ZEND_FUNCTION(cairo_user_font_face_get_text_to_glyphs_func)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	user_font_callable(return_value, font_face, &user_font_text_to_glyphs_key, cairo_user_font_face_get_text_to_glyphs_func(font_face) == user_font_text_to_glyphs);
}

ZEND_FUNCTION(cairo_user_font_face_get_unicode_to_glyph_func)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	user_font_callable(return_value, font_face, &user_font_unicode_to_glyph_key, cairo_user_font_face_get_unicode_to_glyph_func(font_face) == user_font_unicode_to_glyph);
}

ZEND_FUNCTION(cairo_font_options_status)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	zend_long result = (zend_long) cairo_font_options_status(options);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_options_merge)
{
	zval *z_options;
	cairo_font_options_t *options;
	zval *z_other;
	cairo_font_options_t *other;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_OBJECT_OF_CLASS(z_other, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	other = phpcairo_ptr(z_other);
	cairo_font_options_merge(options, other);
}

ZEND_FUNCTION(cairo_font_options_equal)
{
	zval *z_options;
	cairo_font_options_t *options;
	zval *z_other;
	cairo_font_options_t *other;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_OBJECT_OF_CLASS(z_other, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	other = phpcairo_ptr(z_other);
	bool result = cairo_font_options_equal(options, other);
	RETVAL_BOOL(result);
}

ZEND_FUNCTION(cairo_font_options_hash)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	zend_long result = (zend_long) cairo_font_options_hash(options);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_options_set_antialias)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long antialias;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(antialias)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	cairo_font_options_set_antialias(options, (cairo_antialias_t) antialias);
}

ZEND_FUNCTION(cairo_font_options_get_antialias)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	zend_long result = (zend_long) cairo_font_options_get_antialias(options);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_options_set_subpixel_order)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long subpixel_order;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(subpixel_order)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	cairo_font_options_set_subpixel_order(options, (cairo_subpixel_order_t) subpixel_order);
}

ZEND_FUNCTION(cairo_font_options_get_subpixel_order)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	zend_long result = (zend_long) cairo_font_options_get_subpixel_order(options);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_options_set_hint_style)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long hint_style;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(hint_style)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	cairo_font_options_set_hint_style(options, (cairo_hint_style_t) hint_style);
}

ZEND_FUNCTION(cairo_font_options_get_hint_style)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	zend_long result = (zend_long) cairo_font_options_get_hint_style(options);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_options_set_hint_metrics)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long hint_metrics;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(hint_metrics)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	cairo_font_options_set_hint_metrics(options, (cairo_hint_metrics_t) hint_metrics);
}

ZEND_FUNCTION(cairo_font_options_get_hint_metrics)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	zend_long result = (zend_long) cairo_font_options_get_hint_metrics(options);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_options_get_variations)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_live(z_options, 1);
	if (options == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	const char *result = cairo_font_options_get_variations(options);
	if (result != NULL) {
		RETVAL_STRING(result);
	} else {
		RETVAL_NULL();
	}
}

ZEND_FUNCTION(cairo_font_options_set_variations)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_string *variations = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_STR_OR_NULL(variations)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_live(z_options, 1);
	if (options == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_font_options_set_variations(options, variations != NULL ? ZSTR_VAL(variations) : NULL);
}

ZEND_FUNCTION(cairo_font_options_set_color_mode)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long color_mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(color_mode)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	cairo_font_options_set_color_mode(options, (cairo_color_mode_t) color_mode);
}

ZEND_FUNCTION(cairo_font_options_get_color_mode)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	zend_long result = (zend_long) cairo_font_options_get_color_mode(options);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_options_get_color_palette)
{
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	zend_long result = (zend_long) cairo_font_options_get_color_palette(options);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_options_set_color_palette)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long palette_index;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(palette_index)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_ptr(z_options);
	cairo_font_options_set_color_palette(options, (unsigned int) palette_index);
}

ZEND_FUNCTION(cairo_font_options_set_custom_palette_color)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long index;
	double red;
	double green;
	double blue;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(index)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_live(z_options, 1);
	if (options == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_font_options_set_custom_palette_color(options, (unsigned int) index, red, green, blue, alpha);
}

ZEND_FUNCTION(cairo_font_options_get_custom_palette_color)
{
	zval *z_options;
	cairo_font_options_t *options;
	zend_long index;
	zval *z_red;
	double red;
	zval *z_green;
	double green;
	zval *z_blue;
	double blue;
	zval *z_alpha;
	double alpha;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
		Z_PARAM_LONG(index)
		Z_PARAM_ZVAL(z_red)
		Z_PARAM_ZVAL(z_green)
		Z_PARAM_ZVAL(z_blue)
		Z_PARAM_ZVAL(z_alpha)
	ZEND_PARSE_PARAMETERS_END();

	options = phpcairo_live(z_options, 1);
	if (options == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	red = phpcairo_get_double(z_red);
	green = phpcairo_get_double(z_green);
	blue = phpcairo_get_double(z_blue);
	alpha = phpcairo_get_double(z_alpha);
	zend_long result = (zend_long) cairo_font_options_get_custom_palette_color(options, (unsigned int) index, &red, &green, &blue, &alpha);
	phpcairo_set_double(z_red, red);
	phpcairo_set_double(z_green, green);
	phpcairo_set_double(z_blue, blue);
	phpcairo_set_double(z_alpha, alpha);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_select_font_face)
{
	zval *z_cr;
	cairo_t *cr;
	zend_string *family = NULL;
	zend_long slant;
	zend_long weight;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_STR_OR_NULL(family)
		Z_PARAM_LONG(slant)
		Z_PARAM_LONG(weight)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_select_font_face(cr, family != NULL ? ZSTR_VAL(family) : NULL, (cairo_font_slant_t) slant, (cairo_font_weight_t) weight);
}

ZEND_FUNCTION(cairo_set_font_size)
{
	zval *z_cr;
	cairo_t *cr;
	double size;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_DOUBLE(size)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_set_font_size(cr, size);
}

ZEND_FUNCTION(cairo_set_font_matrix)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_set_font_matrix(cr, &matrix);
}

ZEND_FUNCTION(cairo_get_font_matrix)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_matrix;
	cairo_matrix_t matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_matrix, &matrix)) {
		RETURN_THROWS();
	}
	cairo_get_font_matrix(cr, &matrix);
	phpcairo_matrix_out(z_matrix, &matrix);
}

ZEND_FUNCTION(cairo_set_font_options)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	options = phpcairo_ptr(z_options);
	cairo_set_font_options(cr, options);
}

ZEND_FUNCTION(cairo_get_font_options)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	options = phpcairo_ptr(z_options);
	cairo_get_font_options(cr, options);
}

ZEND_FUNCTION(cairo_set_font_face)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	font_face = phpcairo_ptr(z_font_face);
	cairo_set_font_face(cr, font_face);
}

ZEND_FUNCTION(cairo_get_font_face)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_font_face_t *result = cairo_get_font_face(cr);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_font_face_t);
}

ZEND_FUNCTION(cairo_set_scaled_font)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	scaled_font = phpcairo_ptr(z_scaled_font);
	cairo_set_scaled_font(cr, scaled_font);
}

ZEND_FUNCTION(cairo_get_scaled_font)
{
	zval *z_cr;
	cairo_t *cr;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_scaled_font_t *result = cairo_get_scaled_font(cr);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_scaled_font_t);
}

ZEND_FUNCTION(cairo_show_text)
{
	zval *z_cr;
	cairo_t *cr;
	zend_string *utf8 = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_STR_OR_NULL(utf8)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_show_text(cr, utf8 != NULL ? ZSTR_VAL(utf8) : NULL);
}

ZEND_FUNCTION(cairo_text_path)
{
	zval *z_cr;
	cairo_t *cr;
	zend_string *utf8 = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_STR_OR_NULL(utf8)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_text_path(cr, utf8 != NULL ? ZSTR_VAL(utf8) : NULL);
}

ZEND_FUNCTION(cairo_text_extents)
{
	zval *z_cr;
	cairo_t *cr;
	zend_string *utf8 = NULL;
	zval *z_extents;
	cairo_text_extents_t extents;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_STR_OR_NULL(utf8)
		Z_PARAM_OBJECT_OF_CLASS(z_extents, phpcairo_ce_cairo_text_extents_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_text_extents_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	cairo_text_extents(cr, utf8 != NULL ? ZSTR_VAL(utf8) : NULL, &extents);
	phpcairo_text_extents_out(z_extents, &extents);
}

ZEND_FUNCTION(cairo_font_extents)
{
	zval *z_cr;
	cairo_t *cr;
	zval *z_extents;
	cairo_font_extents_t extents;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_cr, phpcairo_ce_cairo_t)
		Z_PARAM_OBJECT_OF_CLASS(z_extents, phpcairo_ce_cairo_font_extents_t)
	ZEND_PARSE_PARAMETERS_END();

	cr = phpcairo_live(z_cr, 1);
	if (cr == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_font_extents_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	cairo_font_extents(cr, &extents);
	phpcairo_font_extents_out(z_extents, &extents);
}

ZEND_FUNCTION(cairo_font_face_reference)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_ptr(z_font_face);
	cairo_font_face_t *result = cairo_font_face_reference(font_face);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_font_face_t);
}

ZEND_FUNCTION(cairo_font_face_get_reference_count)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_ptr(z_font_face);
	zend_long result = (zend_long) cairo_font_face_get_reference_count(font_face);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_face_status)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_font_face_status(font_face);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_font_face_get_type)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_font_face_get_type(font_face);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_scaled_font_create)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;
	zval *z_font_matrix;
	cairo_matrix_t font_matrix;
	zval *z_ctm;
	cairo_matrix_t ctm;
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
		Z_PARAM_OBJECT_OF_CLASS(z_font_matrix, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(z_ctm, phpcairo_ce_cairo_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_font_matrix, &font_matrix)) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_ctm, &ctm)) {
		RETURN_THROWS();
	}
	options = phpcairo_ptr(z_options);
	cairo_scaled_font_t *result = cairo_scaled_font_create(font_face, &font_matrix, &ctm, options);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_scaled_font_t);
}

ZEND_FUNCTION(cairo_scaled_font_reference)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_ptr(z_scaled_font);
	cairo_scaled_font_t *result = cairo_scaled_font_reference(scaled_font);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_scaled_font_t);
}

ZEND_FUNCTION(cairo_scaled_font_get_reference_count)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_ptr(z_scaled_font);
	zend_long result = (zend_long) cairo_scaled_font_get_reference_count(scaled_font);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_scaled_font_status)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_scaled_font_status(scaled_font);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_scaled_font_get_type)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_scaled_font_get_type(scaled_font);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_scaled_font_extents)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;
	zval *z_extents;
	cairo_font_extents_t extents;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_OBJECT_OF_CLASS(z_extents, phpcairo_ce_cairo_font_extents_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_font_extents_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	cairo_scaled_font_extents(scaled_font, &extents);
	phpcairo_font_extents_out(z_extents, &extents);
}

ZEND_FUNCTION(cairo_scaled_font_text_extents)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;
	zend_string *utf8 = NULL;
	zval *z_extents;
	cairo_text_extents_t extents;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_STR_OR_NULL(utf8)
		Z_PARAM_OBJECT_OF_CLASS(z_extents, phpcairo_ce_cairo_text_extents_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_text_extents_in(z_extents, &extents)) {
		RETURN_THROWS();
	}
	cairo_scaled_font_text_extents(scaled_font, utf8 != NULL ? ZSTR_VAL(utf8) : NULL, &extents);
	phpcairo_text_extents_out(z_extents, &extents);
}

ZEND_FUNCTION(cairo_scaled_font_get_font_face)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_font_face_t *result = cairo_scaled_font_get_font_face(scaled_font);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_font_face_t);
}

ZEND_FUNCTION(cairo_scaled_font_get_font_matrix)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;
	zval *z_font_matrix;
	cairo_matrix_t font_matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_OBJECT_OF_CLASS(z_font_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_font_matrix, &font_matrix)) {
		RETURN_THROWS();
	}
	cairo_scaled_font_get_font_matrix(scaled_font, &font_matrix);
	phpcairo_matrix_out(z_font_matrix, &font_matrix);
}

ZEND_FUNCTION(cairo_scaled_font_get_ctm)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;
	zval *z_ctm;
	cairo_matrix_t ctm;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_OBJECT_OF_CLASS(z_ctm, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_ctm, &ctm)) {
		RETURN_THROWS();
	}
	cairo_scaled_font_get_ctm(scaled_font, &ctm);
	phpcairo_matrix_out(z_ctm, &ctm);
}

ZEND_FUNCTION(cairo_scaled_font_get_scale_matrix)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;
	zval *z_scale_matrix;
	cairo_matrix_t scale_matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_OBJECT_OF_CLASS(z_scale_matrix, phpcairo_ce_cairo_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	if (!phpcairo_matrix_in(z_scale_matrix, &scale_matrix)) {
		RETURN_THROWS();
	}
	cairo_scaled_font_get_scale_matrix(scaled_font, &scale_matrix);
	phpcairo_matrix_out(z_scale_matrix, &scale_matrix);
}

ZEND_FUNCTION(cairo_scaled_font_get_font_options)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;
	zval *z_options;
	cairo_font_options_t *options;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
		Z_PARAM_OBJECT_OF_CLASS(z_options, phpcairo_ce_cairo_font_options_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	options = phpcairo_ptr(z_options);
	cairo_scaled_font_get_font_options(scaled_font, options);
}

ZEND_FUNCTION(cairo_toy_font_face_create)
{
	zend_string *family = NULL;
	zend_long slant;
	zend_long weight;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR_OR_NULL(family)
		Z_PARAM_LONG(slant)
		Z_PARAM_LONG(weight)
	ZEND_PARSE_PARAMETERS_END();

	cairo_font_face_t *result = cairo_toy_font_face_create(family != NULL ? ZSTR_VAL(family) : NULL, (cairo_font_slant_t) slant, (cairo_font_weight_t) weight);
	phpcairo_adopt(return_value, result, phpcairo_ce_cairo_font_face_t);
}

ZEND_FUNCTION(cairo_toy_font_face_get_family)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	const char *result = cairo_toy_font_face_get_family(font_face);
	if (result != NULL) {
		RETVAL_STRING(result);
	} else {
		RETVAL_NULL();
	}
}

ZEND_FUNCTION(cairo_toy_font_face_get_slant)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_toy_font_face_get_slant(font_face);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_toy_font_face_get_weight)
{
	zval *z_font_face;
	cairo_font_face_t *font_face;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_font_face, phpcairo_ce_cairo_font_face_t)
	ZEND_PARSE_PARAMETERS_END();

	font_face = phpcairo_live(z_font_face, 1);
	if (font_face == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	zend_long result = (zend_long) cairo_toy_font_face_get_weight(font_face);
	RETVAL_LONG(result);
}

ZEND_FUNCTION(cairo_user_scaled_font_get_foreground_marker)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_t *result = cairo_user_scaled_font_get_foreground_marker(scaled_font);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_pattern_t);
}

ZEND_FUNCTION(cairo_user_scaled_font_get_foreground_source)
{
	zval *z_scaled_font;
	cairo_scaled_font_t *scaled_font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(z_scaled_font, phpcairo_ce_cairo_scaled_font_t)
	ZEND_PARSE_PARAMETERS_END();

	scaled_font = phpcairo_live(z_scaled_font, 1);
	if (scaled_font == NULL && EG(exception) != NULL) {
		RETURN_THROWS();
	}
	cairo_pattern_t *result = cairo_user_scaled_font_get_foreground_source(scaled_font);
	phpcairo_borrow(return_value, result, phpcairo_ce_cairo_pattern_t);
}

void phpcairo_register_text(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

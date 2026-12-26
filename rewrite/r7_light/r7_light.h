/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - Range 7 light/unsorted leaf helpers (R7).
 *
 * Small native leaves from the 0x398000-0x3d687c unsorted range: vector/word
 * copies, fills, component arithmetic and simple selects. Bodies are our own
 * typed dual-target C from decomp/c; amt911's decomp (pinned 5c2e987) confirms
 * semantics and family grouping (copy_counted_pairs, fill_handles, fill_words,
 * copy_words, return_first, first_non_zero, ...). No GPL-derived host/tools
 * source is used.
 */
#ifndef GT_R7_LIGHT_H
#define GT_R7_LIGHT_H

#include "../include/gt_types.h"

/* Source object with a three-word vector at +0x30 (read by 0x3a13cc). */
typedef struct R7LightVec3Source {
    u8 pad_00[0x30];
    u32 vec_30[3];
} R7LightVec3Source;
_Static_assert(offsetof(R7LightVec3Source, vec_30) == 0x30, "vec_30 offset");

/* Three-word / vector copies and fills. */
void light_vec3_copy_003a1174(u32 *dst, u32 *src);
void light_fill_words_until_003a1240(u32 *cursor, u32 *end, u32 *value_src);
void light_gather4_words_003a80d0(u32 *dst, u32 *w0, u32 *w1, u32 *w2, u32 *w3);
void light_zero4_words_003a8ad4(u32 *dst);
void light_vec3_copy_003aa294(u32 *dst, u32 *src);
void light_vec4_copy_003aa824(u32 *dst, u32 *src);
void light_vec4_copy_003b7e68(u32 *dst, u32 *src);

/* Scalar / select leaves. */
u32 light_store_changed_003a63a8(s32 *slot, s32 value);
u32 light_return_first_003a8230(u32 value);
s32 light_first_nonzero_003cb6f4(s32 first, s32 fallback);
s32 light_first_nonzero_003ced68(s32 first, s32 fallback);

/* Float vector arithmetic (PSP soft-float / VFPU-free scalar paths). */
void light_vec3_sub_003a8428(float *out, float *a, float *b);
void light_vec3_cross_003aa2b0(float *out, float *a, float *b);
void light_vec3_add_003aa2fc(float *out, float *a, float *b);
void light_vec3_sub_inplace_003aa330(float *out, float *b);
void light_vec3_negate_003aa364(float *out, float *src);
void light_vec3_from_s32x3_003aa7a0(float *out, s32 *i0, s32 *i1, s32 *i2);
float light_vec3_dot_003b7e94(float *a, float *b);
void light_vec3_scale_003b7ecc(float *out, float *vec, float *scalar_ptr);
void light_vec4_mul_003b7f50(float *out, float *a, float *b);

/* Record initializers: scalar words followed by a copied tail pair. */
u32 *light_set4_words_003a6444(u32 *out, u32 v0, u32 v1, u32 *tail_pair);
u32 *light_set5_words_003a6464(u32 *out, u32 v0, u32 v1, u32 v2, u32 *tail_pair);
u32 *light_set5_words_003a6488(u32 *out, u32 v0, u32 v1, u32 v2, u32 *tail_pair);

/* Range fills (amt911 fill_words / byte and halfword truncating stores). */
void light_fill_words_003acc58(u32 *cursor, u32 *end, u32 *value_src);
void light_fill_words_003acc78(u32 *cursor, u32 *end, u32 *value_src);
void light_fill_bytes_trunc_003ad6ec(u8 *cursor, u8 *end, u32 *value_src);
void light_fill_hwords_trunc_003b4760(u16 *cursor, u16 *end, u32 *value_src);
void light_fill_bytes_from_word_003b48fc(u8 *cursor, u8 *end, u32 *value_src);

/* Byte-flag conditional select. */
s32 light_cond_select_003ced74(s8 flag, s32 value_a, s32 value_b);

/* Typed field read: copy the Vec3 at source +0x30. */
void light_copy_vec3_at_30_003a13cc(u32 *dst, R7LightVec3Source *src);

#endif /* GT_R7_LIGHT_H */

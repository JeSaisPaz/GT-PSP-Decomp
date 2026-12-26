/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7 geometry helpers. */
#ifndef GT_R7_GEOM_H
#define GT_R7_GEOM_H

#include "../include/gt_types.h"

static __inline__ __attribute__((unused)) u32 r7_clz32(u32 x)
{
    return x ? (u32)__builtin_clz(x) : 32u;
}

static __inline__ __attribute__((unused)) float r7_sqrtf(float x)
{
#ifdef __mips__
    float r;
    __asm__("sqrt.s   %0, %1" : "=f"(r) : "f"(x));
    return r;
#else
    /* Plain C replica of the PSP FPU's sqrt.s (same restoring algorithm as
       the EBOOT's own soft-float sqrt): correctly rounded IEEE-754 square
       root, PSP default NaN 0x7fc00000 for negatives, NaN quieted and passed
       through. Verified against host sqrt on positive finite inputs. */
    u32 bits, mag, exponent, mantissa, scaled, remainder, root, accumulated, bit, trial, result;
    s32 unbiased, half;
    u32 shifts;
    __builtin_memcpy(&bits, &x, 4);
    mag = bits & 0x7fffffffu;
    if (mag > 0x7f7fffffu) {
        if (mag > 0x7f800000u) {
            result = bits | 0x00400000u;
        } else if (bits & 0x80000000u) {
            result = 0x7fc00000u;
        } else {
            result = 0x7f800000u;
        }
        __builtin_memcpy(&x, &result, 4);
        return x;
    }
    if (mag == 0)
        return x;
    if (bits & 0x80000000u) {
        result = 0x7fc00000u;
        __builtin_memcpy(&x, &result, 4);
        return x;
    }
    exponent = bits >> 23;
    mantissa = bits;
    if (mag <= 0x7fffffu) {
        shifts = 0;
        while ((mantissa & 0x800000u) == 0) {
            mantissa <<= 1;
            shifts++;
        }
        exponent = exponent - shifts + 1;
    }
    scaled = (mantissa & 0x7fffffu) | 0x800000u;
    unbiased = (s32)exponent - 0x7f;
    if (unbiased & 1)
        scaled <<= 1;
    remainder = scaled << 1;
    half = unbiased >> 1;
    root = 0;
    accumulated = 0;
    bit = 0x1000000u;
    for (shifts = 0x19u; shifts != 0u; --shifts) {
        trial = root + bit;
        if (!((s32)remainder < (s32)trial)) {
            remainder -= trial;
            accumulated += bit;
            root = trial + bit;
        }
        remainder <<= 1;
        bit >>= 1;
    }
    if (remainder != 0)
        accumulated += accumulated & 1u;
    result = (accumulated >> 1) + 0x3f000000u + ((u32)half << 23);
    __builtin_memcpy(&x, &result, 4);
    return x;
#endif
}

static __inline__ __attribute__((unused)) float r7_absf(float x)
{
    u32 bits;
    __builtin_memcpy(&bits, &x, 4);
    bits &= 0x7fffffffu;
    __builtin_memcpy(&x, &bits, 4);
    return x;
}

typedef struct GtVec2 { float x; float y; } GtVec2;
typedef struct GtVec3 { float x; float y; float z; } GtVec3;
typedef struct GtVec4 { float x; float y; float z; float w; } GtVec4;
typedef struct GtQuat { float x; float y; float z; float w; } GtQuat;
typedef struct GtMat2 { float v[4]; } GtMat2;
typedef struct GtMat3 { float v[9]; } GtMat3;
typedef struct GtMat4 { float v[16]; } GtMat4;
typedef struct GtMat4Raw { u32 v[16]; } GtMat4Raw;

typedef struct R7GeomPair {
    u32 pad0;
    u32 word_4;
    u32 word_8;
} R7GeomPair;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtVec2, y) == 4, "GtVec2.y");
_Static_assert(offsetof(GtVec3, z) == 8, "GtVec3.z");
_Static_assert(offsetof(GtVec4, w) == 12, "GtVec4.w");
_Static_assert(offsetof(GtQuat, w) == 12, "GtQuat.w");
_Static_assert(sizeof(GtMat2) == 16, "GtMat2 size");
_Static_assert(sizeof(GtMat3) == 36, "GtMat3 size");
_Static_assert(sizeof(GtMat4) == 64, "GtMat4 size");
_Static_assert(sizeof(GtMat4Raw) == 64, "GtMat4Raw size");
_Static_assert(offsetof(R7GeomPair, word_4) == 4, "R7GeomPair.word_4");
_Static_assert(offsetof(R7GeomPair, word_8) == 8, "R7GeomPair.word_8");
#endif

extern void geom_mat4_transpose_words_0034a700(GtMat4Raw *out, GtMat4Raw *in);
/* @protos */
u32 geom_category_class_00345688(u32 category);
u32 geom_level_store_below_14_00345858(u32 * out, u32 value);
float geom_sign_unit_00345874(float bits_f);
float geom_sin_approx_003459b8(float angle);
float geom_cos_approx_00345cc8(float angle);
float geom_sqrt_nonneg_00345d7c(float x);
float geom_acos_approx_00345d98(float x);
float geom_atan_approx_00346198(float x);
void geom_vec2_scale_00346560(float scale, GtVec2 * v);
void geom_vec3_scale_003465e8(float scale, GtVec3 * v);
void geom_vec3_div_00346610(float divisor, GtVec3 * v);
void geom_vec4_scale_003466a0(float scale, GtVec4 * v);
void geom_vec4_div_003466d4(float divisor, GtVec4 * v);
float geom_vec2_len_sq_00346708(GtVec2 * v);
float geom_vec3_len_sq_00346720(GtVec3 * v);
float geom_vec4_len_sq_00346744(GtVec4 * v);
float geom_vec4_dot_003467ec(GtVec4 * a, GtVec4 * b);
void geom_vec3_cross_0034682c(GtVec3 * out, GtVec3 * a, GtVec3 * b);
void geom_vec4_add_00346890(GtVec4 * out, GtVec4 * a, GtVec4 * b);
void geom_vec4_sub_003468d4(GtVec4 * out, GtVec4 * a, GtVec4 * b);
void geom_vec4_mul_00346918(GtVec4 * out, GtVec4 * a, GtVec4 * b);
float geom_vec3_dot_003469a0(GtVec3 * a, GtVec3 * b);
void geom_vec3_cross_alt_003469d0(GtVec3 * out, GtVec3 * a, GtVec3 * b);
void geom_vec3_add_00346a34(GtVec3 * out, GtVec3 * a, GtVec3 * b);
void geom_vec3_sub_00346a68(GtVec3 * out, GtVec3 * a, GtVec3 * b);
void geom_mat3_transform_vec3_00346b04(GtVec3 * out, GtMat3 * m, GtVec3 * v);
float geom_vec2_dot_00346bcc(GtVec2 * a, GtVec2 * b);
float geom_vec2_cross_00346bec(GtVec2 * a, GtVec2 * b);
void geom_vec2_add_00346c0c(GtVec2 * out, GtVec2 * a, GtVec2 * b);
void geom_vec2_sub_00346c30(GtVec2 * out, GtVec2 * a, GtVec2 * b);
void geom_vec2_mul_00346c54(GtVec2 * out, GtVec2 * a, GtVec2 * b);
void geom_vec4_dot_pair_00346c9c(GtVec2 * out, GtVec4 * a, GtVec4 * b);
void geom_vec3x2_dot_pair_00346d10(GtVec2 * out, float *src, GtVec2 * b);
void geom_mat4_from_quat_tr_00347114(float tx, float ty, float tz, GtQuat * q, GtMat4 * out);
void geom_quat_rotate_vec4_003474a0(GtQuat * q, GtVec4 * out, GtVec4 * v);
void geom_quat_mul_out_003477b4(GtQuat * out, GtQuat * a, GtQuat * b);
void geom_quat_rotate_vec3_0034786c(GtQuat * q, GtVec3 * out, GtVec3 * v);
void geom_mat2_mul_00348fd8(GtMat2 * out, GtMat2 * left, GtMat2 * right);
void geom_vec4_copy_swap_mid_0034905c(GtVec4 * dst, GtVec4 * src);
void geom_word_pair_swap_003490c8(R7GeomPair * pair);
void geom_vec_arr_axpy_003491bc(float scale, float * arr, s32 dst_idx, s32 src_idx);
void geom_mat3_mul_0034924c(GtMat3 * out, GtMat3 * a, GtMat3 * b);
void geom_mat3_transpose_00349434(GtMat3 * out, GtMat3 * in);
void geom_vec_arr_axpy_stride3_00349650(float scale, float * arr, s32 dst_idx, s32 src_idx);
void geom_mat4_reorient_00349ff4(float * m);
void geom_vec_arr_axpy_stride4_0034a24c(float scale, float * arr, s32 dst_idx, s32 src_idx);
void geom_mat4_copy_wordwise_0034a9e0(GtMat4Raw * out, GtMat4Raw * in);
void geom_mat4x3_mul_00349bc4(float * self, float * other);
void geom_mat4_mul_affine_00349994(float * out, float * a, float * b);
void geom_quat_mul_inplace_00347864(GtQuat * out, GtQuat * a);
void geom_mat4_transpose_words_0034a724(GtMat4Raw * out, GtMat4Raw * in);
float geom_tan_approx_00345f68(float x);
/* @end */

#endif

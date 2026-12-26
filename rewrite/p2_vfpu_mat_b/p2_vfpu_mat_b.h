/* GT PSP EBOOT (EU UCES01245 v2.00) - VFPU matrix/vector routines.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md). */
#ifndef GT_P2_VFPU_MAT_B_H
#define GT_P2_VFPU_MAT_B_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

/* Global GU state block (EBOOT 0x00568e00) and command block (EBOOT 0x005690e0). */
extern u8 gen_arru8_00568e00[];
extern u8 gen_arru8_005690e0[];

/* EBOOT helpers outside this band. The first one takes six floats in F12..F17 and the
 * output matrix pointer in A0; the C declaration has the same register-class mapping. */
extern void FUN_00351e30(float f12, float f13, float f14, float f15, float f16, float f17, float *out);
extern const float *FUN_00352ec0(void *block, u32 index);
extern void *FUN_00352c34(void *block);
extern u32 FUN_00353e68(const void *value);
extern void FUN_003537d0(void *state, u32 command, s32 slot, u32 value);
extern void FUN_00353968(float value, s32 id, u32 kind);

/* The state's four lights, from +0x19c. */
typedef struct GtVfpuGuLight {
    float position_00[3];         /* as given */
    float view_position_0c[3];    /* through the view matrix */
    float view_direction_18[3];
    u8 positional_24;             /* 0: directional light (w = 0) */
    u8 pad_25;
    u8 dirty_26[2];
} GtVfpuGuLight;
_Static_assert(sizeof(GtVfpuGuLight) == 40, "GU light size");

/* The pointer slots, dirty mask and lights of the state block at 0x00568e00. */
typedef struct GtVfpuGuState {
    u8 pad_000[0x6c];
    u32 dirty_06c;
    u8 pad_070[0x12c];
    GtVfpuGuLight lights_19c[4];
    u8 pad_23c[0xda4];
    GT_PTR32(const float) view_matrix_fe0;
} GtVfpuGuState;
_Static_assert(offsetof(GtVfpuGuState, view_matrix_fe0) == 0xfe0, "GU state view matrix");

/* The EBOOT passes the light vector in VFPU S000..S003; the native build passes it by address. */
void vfpu_gu_light_position_00353860(GtVfpuGuState *state, s32 slot, const float *position);
void vfpu_gu_light_direction_003538e8(GtVfpuGuState *state, s32 slot, const float *direction);

/* Typed accesses to the 32-bit guest state block. */
static __inline__ __attribute__((unused)) u32 gt_vfpu_word_at(const void *base, u32 offset)
{
    u32 v;
    __builtin_memcpy(&v, (const u8 *)base + offset, 4);
    return v;
}

static __inline__ __attribute__((unused)) void gt_vfpu_put_word_at(void *base, u32 offset, u32 v)
{
    __builtin_memcpy((u8 *)base + offset, &v, 4);
}

static __inline__ __attribute__((unused)) float gt_vfpu_float_at(const void *base, u32 offset)
{
    float v;
    __builtin_memcpy(&v, (const u8 *)base + offset, 4);
    return v;
}

static __inline__ __attribute__((unused)) void gt_vfpu_put_float_at(void *base, u32 offset, float v)
{
    __builtin_memcpy((u8 *)base + offset, &v, 4);
}

static __inline__ __attribute__((unused)) void *gt_vfpu_pointer_at(const void *base, u32 offset)
{
    return gt_ptr_from_u32(gt_vfpu_word_at(base, offset));
}

/* Standard column-major 4x4 matrix product as vmmul.q performs it. */
static __inline__ __attribute__((unused)) void gt_vfpu_mat4_mul_f(float out[16],
                                                                   const float left[16],
                                                                   const float right[16])
{
    int col;
    int row;
    for (col = 0; col < 4; ++col) {
        for (row = 0; row < 4; ++row) {
            out[col * 4 + row] = gt_vdot4(left[row], right[col * 4], left[4 + row], right[col * 4 + 1],
                                          left[8 + row], right[col * 4 + 2], left[12 + row], right[col * 4 + 3]);
        }
    }
}

/* vmmul.q M000, M200(left), M100(right) with the four column stores; the same VFPU banks
 * are loaded and written as the three EBOOT matrix-product helpers use. */
static __inline__ __attribute__((unused)) void gt_vfpu_product_mat4(void *out,
                                                                    const void *left,
                                                                    const void *right)
{
#if defined(__mips__)
    __asm__ volatile(
        "lv.q C200.q, 0(%1)\n\t"
        "lv.q C210.q, 16(%1)\n\t"
        "lv.q C220.q, 32(%1)\n\t"
        "lv.q C230.q, 48(%1)\n\t"
        "lv.q C100.q, 0(%2)\n\t"
        "lv.q C110.q, 16(%2)\n\t"
        "lv.q C120.q, 32(%2)\n\t"
        "lv.q C130.q, 48(%2)\n\t"
        "vmmul.q M000.q, M200.q, M100.q\n\t"
        "sv.q C000.q, 0(%0)\n\t"
        "sv.q C010.q, 16(%0)\n\t"
        "sv.q C020.q, 32(%0)\n\t"
        "sv.q C030.q, 48(%0)\n\t"
        : : "r"(out), "r"(left), "r"(right) : "memory");
#else
    float l[16];
    float r[16];
    float d[16];
    __builtin_memcpy(l, left, 64);
    __builtin_memcpy(r, right, 64);
    gt_vfpu_mat4_mul_f(d, l, r);
    __builtin_memcpy(out, d, 64);
#endif
}

/* Allegrex 4x4 transform (E100/E200, input padded with w = 1 when a 3-vector is given). */
static __inline__ __attribute__((unused)) void gt_vfpu_transform4(float out[4],
                                                                   const float m[16],
                                                                   const float v[4])
{
    int row;
    for (row = 0; row < 4; ++row) {
        out[row] = gt_vdot4(m[row], v[0], m[4 + row], v[1], m[8 + row], v[2], m[12 + row], v[3]);
    }
}

/* Angle reduction used by the three rotating-matrix helpers: q = angle / 90, then
 * q - trunc(q / 4) * 4, matching the VFPU scalar instruction sequence. */
static __inline__ __attribute__((unused)) float gt_vfpu_reduce_angle(float angle)
{
#if defined(__mips__)
    return angle;
#else
    float q = gt_fpu_mul(angle, gt_fpu_from_bits(0x3c360b61u));
    float turns = gt_fpu_trunc_w(gt_fpu_mul(q, 0.25f));
    float whole = gt_fpu_mul(gt_fpu_cvt_s_w(turns), 4.0f);
    return gt_fpu_sub(q, whole);
#endif
}

/* vrot.q lane values for the reduced angle t, given sine/cosine lane indices. */
static __inline__ __attribute__((unused)) void gt_vfpu_rot_col(float out[4],
                                                                float t,
                                                                int sin_lane,
                                                                int cos_lane,
                                                                int negate_sin)
{
#if defined(__mips__)
    (void)out;
    (void)t;
    (void)sin_lane;
    (void)cos_lane;
    (void)negate_sin;
#else
    float sine;
    float cosine;
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 0.0f;
    gt_vsincos(t, &sine, &cosine);
    if (negate_sin) {
        sine = gt_fpu_neg(sine);
    }
    out[sin_lane] = sine;
    out[cos_lane] = cosine;
#endif
}

/* VSCMP sign result: -1, 0 or +1, with the Allegrex NaN ordering rule. */
static __inline__ __attribute__((unused)) int gt_vfpu_cmp_sign(float source, float target)
{
    float difference = source - target;
    if (difference != difference) {
        u32 sb = gt_fpu_bits(source);
        u32 tb = gt_fpu_bits(target);
        s64 sm = (s64)(sb & 0x7fffffffu);
        s64 tm = (s64)(tb & 0x7fffffffu);
        if ((sb & 0x80000000u) != 0u) {
            sm = -sm;
        }
        if ((tb & 0x80000000u) != 0u) {
            tm = -tm;
        }
        return sm > tm ? 1 : (sm < tm ? -1 : 0);
    }
    return difference > 0.0f ? 1 : (difference < 0.0f ? -1 : 0);
}

/* vi2c.q of a VSCMP result: the sign byte in each lane. */
static __inline__ __attribute__((unused)) u32 gt_vfpu_cmp_byte(int sign)
{
    return sign > 0 ? 0x3fu : (sign < 0 ? 0xbfu : 0u);
}

void *vfpu_projection_matrix_00352a88(void *self);
void *vfpu_matrix_product_00352d4c(void *self);
void *vfpu_matrix_product_00352dc0(void *self);
void *vfpu_matrix_product_00352f34(void *self);
void vfpu_scale_matrix_00352270(void *self, float scale0, float scale1, float scale2);
void vfpu_rotate_matrix_xy_00351f14(void *self, float angle);
void vfpu_rotate_matrix_xz_00351fd0(void *self, float angle);
void vfpu_rotate_matrix_yz_0035208c(void *self, float angle);
void vfpu_tfm_point3_active_0035675c(float *out, const void *point);
void vfpu_gu_setup_00353ab8(s32 id, u32 kind, const void *value);
float vfpu_ray_length_00350104(float scale, const void *point, const void *m1, const void *m2, const void *in_c000);
u32 vfpu_frustum_check_003503b4(u32 count, const void *points);

#endif

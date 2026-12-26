/* GT PSP EBOOT (EU UCES01245 v2.00) - VFPU prefix polynomials, rotation matrices and clip tests. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_P2_VFPU_PREFIX_H
#define GT_P2_VFPU_PREFIX_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

/* EBOOT globals and helpers used by these functions. */
extern u8 gen_arru8_00568e00[];
extern const float gen_fdata_004b29b0[];
extern const float gen_fdata_004b29f0[];
extern const float gen_fdata_004b2a10[];
extern const float gen_fdata_004b2a20[];
extern const float gen_fdata_004b2a30[];
extern const u32 gen_data_0056a090[];

extern void FUN_00355118(void *state, u32 flags);
extern void FUN_003512ec(void *state, u32 v2, u32 v3, u32 v4, u32 v5);
extern float *FUN_00352c34(void *cmd_block);

/* 0x000f3d54 particle helpers. */
extern void FUN_000f3528(void *particle, s32 mode);
extern void FUN_000f2f04(float tick, void *particle, float *vec, u32 mode);
extern void FUN_000f2a74(float seed, float spread, float step, float *inner);
extern void FUN_000f2804(float step, void *particle, float *inner);
extern u32 FUN_000f3b48(void *particle, float *pos, float *plane);
extern u32 FUN_000f2678(float *plane, float *pos, float *inner, float *out);
extern void FUN_000f26f8(float *plane, float *inner);
extern u32 FUN_000f37f4(float a, float b, float c, float *inner);
extern float FUN_000f27c0(float x, float z, float *plane);
extern u32 FUN_000f2c78(float a, float step, float *inner, float *zero_vec, float *field_1c,
                        void *emitter, float *plane);

/* Particle effect record (EBOOT pointer layout; offsets documented at each field). */
typedef struct GtParticleRingEntry {
    u8 pad_00[0x10];
    s16 value;            /* +0x10: 1/4096 position, stored as a halfword */
    u8 pad_12[2];
} GtParticleRingEntry;

typedef struct GtParticleEmitter {
    float f0;             /* +0x00 */
    float f4;             /* +0x04 */
    u8 pad_08[8];
    float f10;            /* +0x10 */
} GtParticleEmitter;

typedef struct GtParticle {
    float pos[4];             /* +0x00 */
    float inner[3];           /* +0x10 */
    float ratio_den;          /* +0x1c */
    u8 pad_20[0x0c];
    float half_bounce;        /* +0x2c */
    float age;                /* +0x30 */
    float state_life;         /* +0x34 */
    float state_decay;        /* +0x38 */
    u8 pad_3c[0x10];
    float seed_base;          /* +0x4c */
    float plane[4];           /* +0x50 */
    u8 pad_60[0x0c];
    float position_value;     /* +0x6c */
    float rate_log2;          /* +0x70 */
    GtParticleRingEntry ring[6]; /* +0x74 */
    float one_shot_vec[4];    /* +0xec */
    u8 ring_index;            /* +0xfc */
    u8 ring_count;            /* +0xfd */
    u8 pad_fe[2];
    u32 flags;                /* +0x100 */
} GtParticle;

/* Scalar VFPU vf2iz/vi2f reduction and sine/cosine Taylor polynomial shared by
 * 0x003458ac and the rotation builders.  Coefficients are the EBOOT table
 * 0x004b29b0 (shared by every variant). */
static __inline__ __attribute__((unused)) float gt_vfpu_sincos_lane(float x, int lane)
{
    float half_pi = gt_fpu_from_bits(0x3FC90FDBu);
    float pi = gt_fpu_from_bits(0x40490FDBu);
    float inv_2pi = gt_fpu_mul(gt_fpu_from_bits(0x3EA2F983u), 0.5f);
    float two_pi = gt_fpu_from_bits(0x40C90FDBu);
    float c0 = gt_fpu_from_bits(0xBE2AAAA4u);
    float c1 = gt_fpu_from_bits(0x3C08873Eu);
    float c2 = gt_fpu_from_bits(0xB94FB221u);
    float c3 = gt_fpu_from_bits(0x362E9C4Au);
    float v;
    float scaled;
    float k2pi;
    float t;
    float x2;
    float x3;
    float p;
    s32 k;

    v = gt_fpu_abs(gt_fpu_sub(x, half_pi));
    if (lane != 0) {
        v = gt_fpu_abs(x);
    }
    scaled = gt_fpu_mul(v, inv_2pi);
    k = gt_fpu_trunc_w(scaled);
    k2pi = gt_fpu_mul(gt_fpu_cvt_s_w(k), two_pi);
    t = gt_fpu_sub(gt_fpu_sub(v, pi), k2pi);
    t = gt_fpu_abs(t);
    t = gt_fpu_sub(t, half_pi);

    x2 = gt_fpu_mul(t, t);
    x3 = gt_fpu_mul(x2, t);
    p = gt_fpu_mul(x2, c3);
    p = gt_fpu_add(p, c2);
    p = gt_fpu_mul(p, x2);
    p = gt_fpu_add(p, c1);
    p = gt_fpu_mul(p, x2);
    p = gt_fpu_add(p, c0);
    p = gt_fpu_mul(p, x3);
    return gt_fpu_add(p, t);
}

static __inline__ __attribute__((unused)) void gt_vfpu_sincos_host(float angle, float *s_out, float *c_out)
{
    *s_out = gt_vfpu_sincos_lane(angle, 0);
    *c_out = gt_vfpu_sincos_lane(angle, 1);
}

/* 4x4 matrix multiply in column-major memory layout: out = a * b. */
static __inline__ __attribute__((unused)) void gt_vfpu_mat4_mul_scalar(float out[16], const float a[16],
                                                                        const float b[16])
{
    float res[16];
    int col;
    int row;
    for (col = 0; col < 4; ++col) {
        for (row = 0; row < 4; ++row) {
            res[col * 4 + row] = gt_vdot4(a[0 * 4 + row], b[col * 4 + 0], a[1 * 4 + row], b[col * 4 + 1],
                a[2 * 4 + row], b[col * 4 + 2], a[3 * 4 + row], b[col * 4 + 3]);
        }
    }
    __builtin_memcpy(out, res, sizeof(res));
}

/* Rotation matrix columns as the original VFPU builders store them:
 * axis 0 = X, 1 = Y, 2 = Z (column-major 16 floats). */
static __inline__ __attribute__((unused)) void gt_vfpu_rotation_matrix(int axis, float s, float c, float m[16])
{
    int i;
    for (i = 0; i < 16; ++i) {
        m[i] = 0.0f;
    }
    if (axis == 0) {
        m[0] = 1.0f;
        m[5] = c;
        m[6] = s;
        m[9] = -s;
        m[10] = c;
        m[15] = 1.0f;
    } else if (axis == 1) {
        m[0] = c;
        m[2] = -s;
        m[5] = 1.0f;
        m[8] = s;
        m[10] = c;
        m[15] = 1.0f;
    } else {
        m[0] = c;
        m[1] = s;
        m[4] = -s;
        m[5] = c;
        m[10] = 1.0f;
        m[15] = 1.0f;
    }
}

/* Exact VFPU vexp2.s for 0x000f3d54. */
static __inline__ __attribute__((unused)) float gt_vfpu_exp2_scalar(float x)
{
#if defined(__mips__)
    u32 in = gt_fpu_bits(x);
    u32 out;
    __asm__ volatile(
        "vpfxs x,x,x,x\n\t"
        "mtv %1, S000.s\n\t"
        "vexp2.s S010.s, S000.s\n\t"
        "mfv %0, S010.s\n\t"
        : "=r"(out) : "r"(in) : "memory");
    return gt_fpu_from_bits(out);
#else
    return gt_vexp2(x);
#endif
}

/* trunc.w.s to raw word bits including the PSP NaN/inf saturation. */
static __inline__ __attribute__((unused)) u32 gt_vfpu_trunc_u32(float x)
{
    u32 bits = gt_fpu_bits(x);
    if ((bits & 0x7f800000u) == 0x7f800000u) {
        return (bits & 0x80000000u) ? 0x80000000u : 0x7fffffffu;
    }
    return (u32)gt_fpu_trunc_w(x);
}

void vfpu_sincos_poly_003458ac(float angle, float *s_out, float *c_out);
void vfpu_rotation_y_matrix_0034b174(float angle, float *m_out);
void vfpu_mul_rotation_x_0034b2e4(float angle, float *m);
void vfpu_mul_rotation_y_0034b3b0(float angle, float *m);
void vfpu_mul_rotation_z_0034b47c(float angle, float *m);
u32 vfpu_frustum_points_003502ac(u32 count, const float *points);
void vfpu_emit_colored16_00351218(float f12, float f13, float f14, float f15,
                                 float f16, float f17, float f18, float f19);
u32 vfpu_clip_box_00351bc0(void *cmd_block, const float *corner0, const float *corner1);
void vfpu_matrix_inverse_00353f2c(float *out, const float *in);
void particle_step_000f3d54(float step, GtParticle *particle, GtParticleEmitter *emitter);

#endif

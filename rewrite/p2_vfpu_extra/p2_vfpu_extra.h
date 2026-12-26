/* GT PSP EBOOT (EU UCES01245 v2.00) - VFPU particle, voice and axis-rotation helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_P2_VFPU_EXTRA_H
#define GT_P2_VFPU_EXTRA_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

/* Callback table at EBOOT 0x0048c7f8 (four handlers selected by voice mode). */
typedef void (*GtVfpuExtraCallback)(void *self, void *arg1, void *arg2);
extern GT_FNPTR32(GtVfpuExtraCallback) gen_tbl_0048c7f8[4];

/* View block type used by the 0x000f42d0 callbacks. */
typedef struct GtVfpuExtraView GtVfpuExtraView;

/* Helpers outside this folder. */
extern void *FUN_003510e0(s32 value);
extern void FUN_003515f8(void *object);
extern void FUN_003516a0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern void FUN_00351588(u32 a, u32 b);
extern void FUN_000f24d4(float limit, float *values);
extern void FUN_000f4804(float *out, const float *record, const GtVfpuExtraView *view);
extern void FUN_000f4688(float *out, const float *position, const GtVfpuExtraView *view);
extern void FUN_002d3314(float *out);
extern void FUN_002d391c(float value, float rate, float scale, float *local);

/* 0x000f42d0 particle record: six 20-byte ring entries from +0x74, cursor bytes at +0xfc/+0xfd. */
typedef struct GtVfpuExtraRingEntry {
    float p[4];   /* +0x00: input point for FUN_000f4804 */
    s16 value;    /* +0x10: alpha numerator, scaled by 1/4096 */
    s16 pad_12;   /* +0x12 */
} GtVfpuExtraRingEntry;

typedef struct GtVfpuExtraParticle {
    float pos[3];                    /* +0x00: local position */
    u8 pad_0c[0x20];                 /* +0x0c..+0x2b */
    float half_bounce;               /* +0x2c: scale source */
    u8 pad_30[0x0c];                 /* +0x30..+0x3b */
    float transformed[3];            /* +0x3c: FUN_000f4688 output */
    u32 color24;                     /* +0x48: cached RGB word with alpha 0x66 */
    u8 pad_4c[0x20];                 /* +0x4c..+0x6b */
    float position_value;            /* +0x6c: denominator, clamped to at least 1 */
    u8 pad_70[0x04];                 /* +0x70..+0x73 */
    GtVfpuExtraRingEntry ring[6];    /* +0x74..+0xeb */
    u8 pad_ec[0x10];                 /* +0xec..+0xfb */
    u8 ring_index;                   /* +0xfc: current ring cursor */
    u8 ring_count;                   /* +0xfd: number of vertices to emit */
    u8 pad_fe[2];                    /* +0xfe..+0xff */
} GtVfpuExtraParticle;

/* 0x000f42d0 view block: transform matrix at +0x40, origin at +0xe0,
 * projection vector at +0x110 and perspective denominator at +0x130. */
struct GtVfpuExtraView {
    u8 pad_000[0x40];
    float matrix[16];   /* +0x40..+0x7f */
    u8 pad_080[0x60];   /* +0x80..+0xdf */
    float origin[4];    /* +0xe0..+0xef */
    u8 pad_f0[0x20];    /* +0xf0..+0x10f */
    float vec_110[4];   /* +0x110..+0x11f */
    u8 pad_120[0x10];   /* +0x120..+0x12f */
    float f130;         /* +0x130 */
};

/* 0x002d05f4 voice init state: first 0x80 bytes are vector/matrix slots,
 * callback word at +0x80, mode/index bytes at +0x84/+0x85, records from +0x9c. */
typedef struct GtVfpuExtraVoiceRecord {
    u32 kind;     /* +0x00: mode selector (2 when equal to 1) */
    s32 rate;     /* +0x04: integer sample-rate value */
    u32 pad_08;   /* +0x08 */
    float value;  /* +0x0c: channel gain */
} GtVfpuExtraVoiceRecord;

typedef struct GtVfpuExtraVoiceState {
    float zero_00[12];               /* +0x00..+0x2f: zeroed head */
    u32 field_30;                    /* +0x30: cleared */
    float field_34;                  /* +0x34: smoother coefficient */
    float field_38;                  /* +0x38: scaled gain */
    u8 pad_3c[0x04];                 /* +0x3c..+0x3f */
    float zero_40[8];                /* +0x40..+0x5f: cleared block */
    float neg_60[4];                 /* +0x60: negated vector */
    float pos_70[4];                 /* +0x70: vector */
    u8 tail[0x1c];                   /* +0x80..+0x9b: callback(+0), mode(+4), index(+5) */
    GtVfpuExtraVoiceRecord records[4]; /* +0x9c..+0xdb */
} GtVfpuExtraVoiceState;

/* Typed little-endian/guest-layout field access (pointer slots stay 32-bit on both targets). */
static __inline__ __attribute__((unused)) u32 gt_vfpu_extra_word_at(const void *base, u32 offset)
{
    u32 value;
    __builtin_memcpy(&value, (const u8 *)base + offset, 4);
    return value;
}

static __inline__ __attribute__((unused)) void gt_vfpu_extra_put_word_at(void *base, u32 offset, u32 value)
{
    __builtin_memcpy((u8 *)base + offset, &value, 4);
}

static __inline__ __attribute__((unused)) float gt_vfpu_extra_float_at(const void *base, u32 offset)
{
    float value;
    __builtin_memcpy(&value, (const u8 *)base + offset, 4);
    return value;
}

static __inline__ __attribute__((unused)) void gt_vfpu_extra_put_float_at(void *base, u32 offset, float value)
{
    __builtin_memcpy((u8 *)base + offset, &value, 4);
}

static __inline__ __attribute__((unused)) void *gt_vfpu_extra_pointer_at(const void *base, u32 offset)
{
    u32 bits;
    void *pointer = 0;
    __builtin_memcpy(&bits, (const u8 *)base + offset, 4);
    __builtin_memcpy(&pointer, &bits, sizeof(bits));
    return pointer;
}

/* Exact Allegrex 3-component dot product (vdot.t). */
static __inline__ __attribute__((unused)) float gt_vfpu_extra_dot3(const float a[3], const float b[3])
{
#if defined(__mips__)
    float result;
    __asm__ volatile(
        "lv.s S000.s, 0(%1)\n\t"
        "lv.s S001.s, 4(%1)\n\t"
        "lv.s S002.s, 8(%1)\n\t"
        "lv.s S010.s, 0(%2)\n\t"
        "lv.s S011.s, 4(%2)\n\t"
        "lv.s S012.s, 8(%2)\n\t"
        "vdot.t S020.s, C000.t, C010.t\n\t"
        "sv.s S020.s, %0\n\t"
        : "=m"(result) : "r"(a), "r"(b) : "memory");
    return result;
#else
    return gt_vdot4(a[0], b[0], a[1], b[1], a[2], b[2], 0.0f, 0.0f);
#endif
}

/* VFPU vrot.p [s,c] over a quarter-turn angle. */
static __inline__ __attribute__((unused)) void gt_vfpu_extra_vrot_sincos(float quarter_turns,
                                                                          float *sin_out,
                                                                          float *cos_out)
{
#if defined(__mips__)
    float sine;
    float cosine;
    __asm__ volatile(
        "mtv %2, S002.s\n\t"
        "vrot.p C000.p, S002.s, [s,c]\n\t"
        "sv.s S000.s, %0\n\t"
        "sv.s S001.s, %1\n\t"
        : "=m"(sine), "=m"(cosine)
        : "r"(gt_fpu_bits(quarter_turns))
        : "memory");
    *sin_out = sine;
    *cos_out = cosine;
#else
    gt_vsincos(quarter_turns, sin_out, cos_out);
#endif
}

/* Column-major 4x4 matrix product as vmmul.q computes it (out = left * right). */
static __inline__ __attribute__((unused)) void gt_vfpu_extra_mat4_mul(float out[16],
                                                                       const float left[16],
                                                                       const float right[16])
{
    float l[16];
    float r[16];
    float d[16];
    int col;
    int row;

    __builtin_memcpy(l, left, sizeof(l));
    __builtin_memcpy(r, right, sizeof(r));
    for (col = 0; col < 4; ++col) {
        for (row = 0; row < 4; ++row) {
            d[col * 4 + row] = gt_vdot4(l[0 * 4 + row], r[col * 4 + 0], l[1 * 4 + row], r[col * 4 + 1],
                l[2 * 4 + row], r[col * 4 + 2], l[3 * 4 + row], r[col * 4 + 3]);
        }
    }
    __builtin_memcpy(out, d, sizeof(d));
}

void vfpu_particle_batch_000f42d0(GtVfpuExtraParticle *particle, GtVfpuExtraView *view);
void vfpu_voice_setup_002d05f4(GtVfpuExtraVoiceState *state, void *context_a, void *context_b);
void vfpu_rotate_axis_00352148(void *self, float angle, float axis_x, float axis_y, float axis_z);

/* Voice filter and level meter (handlers of gen_tbl_0048c7f8): interleaved stereo s16 at `pcm`,
 * handled two frames at a time as the lanes L0 R0 L1 R1. */
typedef struct GtVfpuVoiceMeter {
    float carry_00[4];      /* +0x00: filter memory L R (then the last unscaled output) */
    float peak_10[4];       /* +0x10: running |max| per lane */
    float energy_20[4];     /* +0x20: running sum of squares per lane */
    s32 frames_30;          /* +0x30: frames since the last report */
    float pole_34;          /* +0x34 */
    float gain_38;          /* +0x38 */
    u8 pad_3c[0x4c];
    float peak_88[2];       /* +0x88: reported peak L R */
    float rms_90[2];        /* +0x90: reported RMS L R */
    u8 clipped_98[2];       /* +0x98: reported peak at full scale */
} GtVfpuVoiceMeter;

_Static_assert(offsetof(GtVfpuVoiceMeter, peak_88) == 0x88, "voice meter peak");
_Static_assert(offsetof(GtVfpuVoiceMeter, clipped_98) == 0x98, "voice meter clip flags");

/* Report every 0.2 s at 44100 Hz. */
#define GT_VFPU_METER_PERIOD 8820

/* vs2i.p + vi2f.q ,31 */
static __inline__ __attribute__((unused)) float gt_vfpu_extra_from_s16(s16 v)
{
    return (float)v * (1.0f / 32768.0f);
}

/* vf2iz.q ,31 + vi2s.q */
static __inline__ __attribute__((unused)) s16 gt_vfpu_extra_to_s16(float v)
{
    float scaled = gt_fpu_mul(v, 2147483648.0f);
    s32 whole;

    if (scaled >= 2147483648.0f)
        whole = 0x7fffffff;
    else if (scaled < -2147483648.0f)
        whole = -0x7fffffff - 1;
    else
        whole = (s32)scaled;
    return (s16)(whole >> 16);
}

/* One-pole recursion shared by the filtering handlers: two frames in, two frames out. */
static __inline__ __attribute__((unused)) void gt_vfpu_extra_filter_pair(GtVfpuVoiceMeter *self, const s16 *pcm, float out[4])
{
    s32 lane;

    for (lane = 0; lane < 4; ++lane) {
        float sum = gt_fpu_add(gt_vfpu_extra_from_s16(pcm[lane]), self->carry_00[lane & 1]);

        self->carry_00[lane & 1] = gt_fpu_mul(sum, self->pole_34);
        self->carry_00[2 + (lane & 1)] = sum;
        out[lane] = gt_fpu_mul(sum, self->gain_38);
    }
}

/* vmax.q |x| / sum of squares over one lane group. */
static __inline__ __attribute__((unused)) void gt_vfpu_extra_measure(const float x[4], float peak[4], float energy[4])
{
    s32 lane;

    for (lane = 0; lane < 4; ++lane) {
        float level = gt_fpu_abs(x[lane]);

        if (peak[lane] < level)
            peak[lane] = level;
        energy[lane] = gt_fpu_add(energy[lane], gt_fpu_mul(x[lane], x[lane]));
    }
}

/* Fold one block's levels into the running ones. */
static __inline__ __attribute__((unused)) void gt_vfpu_extra_accumulate(GtVfpuVoiceMeter *self, const float peak[4], const float energy[4])
{
    s32 lane;

    for (lane = 0; lane < 4; ++lane) {
        if (self->peak_10[lane] < peak[lane])
            self->peak_10[lane] = peak[lane];
        self->energy_20[lane] = gt_fpu_add(energy[lane], self->energy_20[lane]);
    }
}

void vfpu_voice_report_levels_002d07e4(GtVfpuVoiceMeter *self);
void vfpu_voice_filter_metered_002d09e8(GtVfpuVoiceMeter *self, s16 *pcm, s32 frames);
void vfpu_voice_filter_002d0b78(GtVfpuVoiceMeter *self, s16 *pcm, s32 frames);
void vfpu_voice_meter_002d0df4(GtVfpuVoiceMeter *self, const s16 *pcm, s32 frames);

#endif

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - R3 unsorted misc rewrites (small
 * functions from the hot_batch_* / new_batch_* translation units below 0x184000).
 */
#ifndef GT_R3_MISC_H
#define GT_R3_MISC_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"
#include "../r3_leaves/r3_leaves.h"

static __inline__ __attribute__((unused)) u32 r3m_fbits(float f) { u32 u; __builtin_memcpy(&u, &f, 4); return u; }
static __inline__ __attribute__((unused)) float r3m_bitsf(u32 u) { float f; __builtin_memcpy(&f, &u, 4); return f; }
static __inline__ __attribute__((unused)) float r3m_mul(float a, float b) { return gt_fpu_mul(a, b); }

typedef struct R3MiscStateSetup {
    u8 pad0[0x0C];
    GT_PTR32(R3CarSpec) setup;
} R3MiscStateSetup;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3MiscStateSetup) == 0x10, "R3MiscStateSetup size");
#endif

/* Tooltip/misc view with the two floats at +0x208/+0x20C. */
typedef struct R3MiscTipState {
    u8 pad_00[0x208];
    float limit_208;
    float value_20C;
} R3MiscTipState;
_Static_assert(offsetof(R3MiscTipState, limit_208) == 0x208, "R3MiscTipState limit_208");
_Static_assert(offsetof(R3MiscTipState, value_20C) == 0x20c, "R3MiscTipState value_20C");

/* Tooltip view with base +0xA0 and scale +0xC0. */
typedef struct R3MiscTooltipState {
    u8 pad_00[0xA0];
    float base_A0;
    u8 pad_A4[0x1C];
    float scale_C0;
} R3MiscTooltipState;
_Static_assert(offsetof(R3MiscTooltipState, base_A0) == 0xa0, "R3MiscTooltipState base_A0");
_Static_assert(offsetof(R3MiscTooltipState, scale_C0) == 0xc0, "R3MiscTooltipState scale_C0");

float misc_001731f4_float_cell_94(R3UpdateContext *self, u32 row, u32 col);
void misc_001732c0_store_pair_1b8(float x12, float x13, R3UpdateContext *self, u32 value);
void misc_001732e0_store_quad_1c8(float x12, float x13, float x14, float x15, R3UpdateContext *self);
void misc_001733bc_set_slot_byte(R3UpdateContext *self, u32 index, s32 offset, u32 value);
u32 misc_00173558_slot_set_one(R3UpdateContext *self, u32 index);
float misc_001735d8_halved_over_60(R3UpdateContext *self);
u32 misc_0017a39c_scaled_20c_below_208(const R3MiscTipState *self);
float misc_0017f3ac_base_plus_21_scaled(const R3MiscTooltipState *self);
float misc_0013acc4_rpm_from_profile(float x, R3MiscStateSetup *self);

#endif

/* GT PSP EBOOT (EU UCES01245 v2.00) - hand-typed overlap-field recovery folder. */
/* Each function here was skipped by tools/gen with "overlapping fields <view>": the class
 * registry refused to merge views that access one guest offset through incompatible spans
 * (word + overlapping bytes/halfwords, or a word that is both a pointer and a scalar).
 * They are recovered by hand with explicit packed structs / anonymous unions. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md).
 * Their recompiler-style bodies were used as call/control reference only; no GPL-derived
 * file is among these addresses. */
#ifndef GT_GEN_P2R9_OVERLAP_B_H
#define GT_GEN_P2R9_OVERLAP_B_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"

/* ---- shared externs: EBOOT code callees (address-suffixed) ---- */
extern s32 FUN_003172f4(s32 base, s32 index, s32 out_base);

/* ===================================================================== */
/* 0x0031740c - tail thunk: repack (s16,hword0; u8,+2; u8,+3) -> 0x3172f4 */
/* ===================================================================== */
struct __attribute__((may_alias)) View_0031740c {
    s16 hword_0;   /* +0  lh a0,0(a0)  (sign-extended) */
    u8  byte_2;    /* +2  lbu a1,2(a0) (zero-extended) */
    u8  byte_3;    /* +3  lbu a2,3(a0) (zero-extended) */
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(struct View_0031740c) == 4, "View_0031740c size");
_Static_assert(offsetof(struct View_0031740c, byte_2) == 2, "View_0031740c.byte_2");
_Static_assert(offsetof(struct View_0031740c, byte_3) == 3, "View_0031740c.byte_3");
#endif
extern s32 p2r9_overlap_b_0031740c(struct View_0031740c *obj);

/* ===================================================================== */
/* 0x0031c68c - ring cursor clamp/advance with wrap flag                  */
/* ===================================================================== */
struct __attribute__((may_alias)) RingView_0031c68c {
    u32 cursor;   /* +0x00 current cursor (uVar2/uVar3) */
    u32 lo;       /* +0x04 lower bound / start (uVar4)  */
    u32 hi;       /* +0x08 upper bound / end   (uVar5)  */
    union {
        u32 word; /* +0x0c flags word (param_1[3]) */
        struct {
            u8 mode;    /* +0x0c low byte: 0 = clamp, nonzero = wrap */
            u8 wrapped; /* +0x0d wrap result flag: 0 / 1 */
            u8 pad_e;
            u8 pad_f;
        } byte;
    } flags;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(struct RingView_0031c68c, cursor) == 0x0, "RingView_0031c68c.cursor");
_Static_assert(offsetof(struct RingView_0031c68c, lo) == 0x4, "RingView_0031c68c.lo");
_Static_assert(offsetof(struct RingView_0031c68c, hi) == 0x8, "RingView_0031c68c.hi");
_Static_assert(offsetof(struct RingView_0031c68c, flags) == 0xc, "RingView_0031c68c.flags");
_Static_assert(offsetof(struct RingView_0031c68c, flags.byte.mode) == 0xc, "RingView_0031c68c.mode");
_Static_assert(offsetof(struct RingView_0031c68c, flags.byte.wrapped) == 0xd, "RingView_0031c68c.wrapped");
#endif
extern u32 p2r9_overlap_b_0031c68c(struct RingView_0031c68c *ring, s32 delta);

#endif /* GT_GEN_P2R9_OVERLAP_B_H */

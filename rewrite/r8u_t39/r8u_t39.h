/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 8u readable helpers (hand written). */
#ifndef GT_R8U_T39_H
#define GT_R8U_T39_H

#include "../include/gt_types.h"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#define R8U_A(x) ((u32)(__UINTPTR_TYPE__)(x))
#define R8U_P(x) ((void *)(__UINTPTR_TYPE__)(x))

struct R8uT39Vt;
typedef void (*GtFn_R8uT39Vt_f_4)(struct R8uT39Vt *, void *, void *, float);
struct R8uT39Vt {
    u8 pad_0[4];
    GT_FNPTR32(GtFn_R8uT39Vt_f_4) f_4;
};

struct R8uT39Owner {
    GT_PTR32(struct R8uT39Vt) f_0;
};

struct R8uT39Target {
    u8 pad_0[0xb4];
    GT_PTR32(struct R8uT39Owner) f_b4;
    GT_PTR32(struct R8uT39Owner) f_b8;
    GT_PTR32(struct R8uT39Owner) f_bc;
    GT_PTR32(struct R8uT39Owner) f_c0;
    u8 pad_c4[0x40];
    GT_PTR32(void) f_104;
    GT_PTR32(void) f_108;
    GT_PTR32(void) f_10c;
    u8 pad_110[0x10];
    u8 pad_120[0x9650];
};

extern void r8u_t39_h_00360654(void *object);
extern void r8u_t39_h_00340818(void *object);
extern void r8u_t39_h_0032bf20(void *object);
extern void r8u_t39_h_003048ac(void *object);
void r8u_t39_004486a4(u32 value, struct R8uT39Target *target, u32 value3, float fvalue4);

#endif

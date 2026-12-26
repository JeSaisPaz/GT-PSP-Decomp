/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 8u readable helpers (hand written). */
#ifndef GT_R8U_T37_H
#define GT_R8U_T37_H

#include "../include/gt_types.h"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#define R8U_A(x) ((u32)(__UINTPTR_TYPE__)(x))
#define R8U_P(x) ((void *)(__UINTPTR_TYPE__)(x))

struct R8uT37Buf;
struct R8uT37Dec;

typedef s32 (*GtFn_R8uT37BufVt_f_2c)(struct R8uT37Buf *, s32);
struct R8uT37BufVt {
    u8 pad_0[0x2c];
    GT_FNPTR32(GtFn_R8uT37BufVt_f_2c) f_2c;
};

struct R8uT37Buf {
    GT_PTR32(struct R8uT37BufVt) f_0;
    GT_PTR32(u8) f_4;
    GT_PTR32(u8) f_8;
};

struct R8uT37Stream {
    u8 pad_0[0x78];
    GT_PTR32(struct R8uT37Buf) f_78;
};

typedef void (*GtFn_R8uT37DecVt_f_10)(void *, struct R8uT37Dec *, u32, u32, u32, u32, float, float, float);
typedef s32 (*GtFn_R8uT37DecVt_f_24)(struct R8uT37Dec *);
struct R8uT37DecVt {
    u8 pad_0[0x10];
    GT_FNPTR32(GtFn_R8uT37DecVt_f_10) f_10;
    u8 pad_14[0x10];
    GT_FNPTR32(GtFn_R8uT37DecVt_f_24) f_24;
};

struct R8uT37Dec {
    GT_PTR32(struct R8uT37DecVt) f_0;
    GT_PTR32(u8) f_4;
    GT_PTR32(u8) f_8;
    GT_PTR32(u8) f_c;
    u8 pad_10[0x1c];
    u32 f_2c;
    u8 pad_30[0x51];
    u8 f_81;
    u8 f_82;
    u8 f_83;
    GT_PTR32(u8) f_84;
    GT_PTR32(u8) f_88;
    u8 f_8c;
    u8 pad_8d[3];
};

struct R8uT37DecodePair {
    s32 f_0;
    s32 f_4;
};

extern void r8u_t37_h_00451fdc(void *out, struct R8uT37Stream *stream, u32 mode);
extern void r8u_t37_h_00450cfc(void *ios, u32 state);
int *r8u_t37_00452804(int *stream, char value);
u32 r8u_t37_00472e74(struct R8uT37Dec *decoder, u32 value, float fvalue3, float fvalue4, float fvalue5);

#endif

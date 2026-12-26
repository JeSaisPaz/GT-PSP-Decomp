#ifndef R8U_SPECIAL_H
#define R8U_SPECIAL_H

#include "../include/gt_types.h"

typedef struct R8uRec0043a450 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4))) R8uRec0043a450;
_Static_assert(sizeof(R8uRec0043a450) == 8, "R8uRec0043a450 size");

typedef struct R8uValue0043ca80 {
    u32 f_0;
} __attribute__((packed, aligned(4))) R8uValue0043ca80;
_Static_assert(sizeof(R8uValue0043ca80) == 4, "R8uValue0043ca80 size");

typedef struct R8uStr0044cf00 {
    s8 flag;
    u8 pad[3];
    GT_PTR32(u8) data;
    s32 len;
} __attribute__((packed, aligned(4))) R8uStr0044cf00;
typedef struct R8uNode0044cf00 R8uNode0044cf00;
typedef struct R8uTree0044cf00 R8uTree0044cf00;
struct R8uNode0044cf00 {
    u32 color;
    GT_PTR32(R8uNode0044cf00) parent;
    GT_PTR32(R8uNode0044cf00) left;
    GT_PTR32(R8uNode0044cf00) right;
    R8uStr0044cf00 key;
} __attribute__((packed, aligned(4)));
struct R8uTree0044cf00 {
    u32 f_0;
    R8uNode0044cf00 header;
} __attribute__((packed, aligned(4)));
#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R8uStr0044cf00) == 12, "R8uStr0044cf00 size");
_Static_assert(sizeof(R8uNode0044cf00) == 28, "R8uNode0044cf00 size");
_Static_assert(sizeof(R8uTree0044cf00) == 32, "R8uTree0044cf00 size");
#endif

typedef struct R8uOut004579a4 {
    s32 f_0;
} __attribute__((packed, aligned(4))) R8uOut004579a4;
_Static_assert(sizeof(R8uOut004579a4) == 4, "R8uOut004579a4 size");

void r8u_fn_0043a450(R8uRec0043a450 *self, R8uRec0043a450 *end, u32 unused3, u32 value4);
GT_PTR32(u32) *r8u_fn_0043ca80(GT_PTR32(u32) *self, GT_PTR32(u32) *end, R8uValue0043ca80 *third);
R8uNode0044cf00 *r8u_fn_0044cf00(R8uTree0044cf00 *tree, R8uStr0044cf00 *key);
R8uNode0044cf00 *r8u_fn_0044d058(R8uTree0044cf00 *tree, R8uStr0044cf00 *key);
void r8u_fn_004579a4(u32 unused1, u8 *str, s32 count, s8 ch, u8 *range_end, u8 *out, u8 *range_start, R8uOut004579a4 *out_ptr);

#endif

#ifndef R8U_T06_H
#define R8U_T06_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

typedef struct R8uV00442508_0 R8uV00442508_0;
typedef struct R8uV00442508_1 R8uV00442508_1;
struct R8uV00442508_0 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00442508_1 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044253c_0 R8uV0044253c_0;
typedef struct R8uV0044253c_1 R8uV0044253c_1;
typedef struct R8uV0044253c_2 R8uV0044253c_2;
struct R8uV0044253c_0 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0044253c_1 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0044253c_2 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442594_0 R8uV00442594_0;
typedef struct R8uV00442594_1 R8uV00442594_1;
typedef struct R8uV00442594_2 R8uV00442594_2;
struct R8uV00442594_0 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00442594_1 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00442594_2 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004425ec_0 R8uV004425ec_0;
typedef struct R8uV004425ec_1 R8uV004425ec_1;
typedef struct R8uV004425ec_2 R8uV004425ec_2;
struct R8uV004425ec_0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV004425ec_1 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV004425ec_2 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004426e0_0 R8uV004426e0_0;
typedef struct R8uV004426e0_1 R8uV004426e0_1;
typedef struct R8uV004426e0_2 R8uV004426e0_2;
struct R8uV004426e0_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV004426e0_1 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV004426e0_2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442718_0 R8uV00442718_0;
typedef struct R8uV00442718_1 R8uV00442718_1;
typedef struct R8uV00442718_2 R8uV00442718_2;
struct R8uV00442718_0 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00442718_1 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV00442718_2 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442744_0 R8uV00442744_0;
typedef struct R8uV00442744_1 R8uV00442744_1;
typedef struct R8uV00442744_2 R8uV00442744_2;
struct R8uV00442744_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00442744_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00442744_2 {
    float f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442854_0 R8uV00442854_0;
typedef struct R8uV00442854_1 R8uV00442854_1;
typedef struct R8uV00442854_2 R8uV00442854_2;
typedef struct R8uV00442854_3 R8uV00442854_3;
typedef struct R8uV00442854_4 R8uV00442854_4;
typedef struct R8uV00442854_5 R8uV00442854_5;
struct R8uV00442854_0 {
    u8 pad_0[6];
    s16 f_6;
} __attribute__((packed, aligned(4)));
struct R8uV00442854_1 {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00442854_2 {
    s16 f_0;
    s16 f_2;
    s32 f_4;
    GT_PTR32(R8uV00442854_3) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00442854_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
struct R8uV00442854_4 {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(R8uV00442854_5) f_8;
    GT_PTR32(R8uV00442854_0) f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00442854_5 {
    u8 pad_0[6];
    s16 f_6;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004428e4_0 R8uV004428e4_0;
typedef struct R8uV004428e4_1 R8uV004428e4_1;
struct R8uV004428e4_0 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV004428e4_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442a5c_0 R8uV00442a5c_0;
typedef struct R8uV00442a5c_1 R8uV00442a5c_1;
struct R8uV00442a5c_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00442a5c_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442cb0_0 R8uV00442cb0_0;
typedef struct R8uV00442cb0_1 R8uV00442cb0_1;
typedef struct R8uV00442cb0_2 R8uV00442cb0_2;
typedef struct R8uV00442cb0_3 R8uV00442cb0_3;
typedef struct R8uV00442cb0_4 R8uV00442cb0_4;
typedef struct R8uV00442cb0_5 R8uV00442cb0_5;
struct R8uV00442cb0_0 {
    u8 pad_0[82];
    s16 f_52;
} __attribute__((packed, aligned(4)));
struct R8uV00442cb0_1 {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00442cb0_2 {
    s16 f_0;
    s16 f_2;
    s32 f_4;
    GT_PTR32(R8uV00442cb0_3) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00442cb0_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
struct R8uV00442cb0_4 {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(R8uV00442cb0_5) f_8;
    GT_PTR32(R8uV00442cb0_0) f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00442cb0_5 {
    u8 pad_0[82];
    s16 f_52;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442ddc_0 R8uV00442ddc_0;
struct R8uV00442ddc_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442e38_0 R8uV00442e38_0;
typedef struct R8uV00442e38_1 R8uV00442e38_1;
typedef struct R8uV00442e38_2 R8uV00442e38_2;
struct R8uV00442e38_0 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV00442e38_1 {
    s16 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV00442e38_2 {
    s16 f_0;
    s16 f_2;
    s16 f_4;
    s16 f_6;
    s16 f_8;
    s16 f_a;
    s16 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00443034_0 R8uV00443034_0;
typedef struct R8uV00443034_1 R8uV00443034_1;
struct R8uV00443034_0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00443034_1 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004430b4_0 R8uV004430b4_0;
typedef struct R8uV004430b4_1 R8uV004430b4_1;
struct R8uV004430b4_0 {
    u16 f_0;
    u16 f_2;
    u16 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV004430b4_1 {
    u16 f_0;
    u16 f_2;
    u16 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00443104_0 R8uV00443104_0;
typedef struct R8uV00443104_1 R8uV00443104_1;
struct R8uV00443104_0 {
    u16 f_0;
    u16 f_2;
    u16 f_4;
    u16 f_6;
} __attribute__((packed, aligned(4)));
struct R8uV00443104_1 {
    u16 f_0;
    u16 f_2;
    u16 f_4;
    u16 f_6;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00443150_0 R8uV00443150_0;
struct R8uV00443150_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004431ac_0 R8uV004431ac_0;
struct R8uV004431ac_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00443208_0 R8uV00443208_0;
typedef struct R8uV00443208_1 R8uV00443208_1;
typedef struct R8uV00443208_2 R8uV00443208_2;
struct R8uV00443208_0 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV00443208_1 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV00443208_2 {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    s32 f_c;
    s32 f_10;
    s32 f_14;
    s32 f_18;
} __attribute__((packed, aligned(4)));

void r8u_fn_00442508(R8uV00442508_0 * self, R8uV00442508_1 * other);
void r8u_fn_0044253c(R8uV0044253c_0 * self, R8uV0044253c_1 * other, R8uV0044253c_2 * third);
void r8u_fn_00442594(R8uV00442594_0 * self, R8uV00442594_1 * other, R8uV00442594_2 * third);
void r8u_fn_004425ec(R8uV004425ec_0 * self, R8uV004425ec_1 * other, R8uV004425ec_2 * third);
void r8u_fn_004426e0(R8uV004426e0_0 * self, R8uV004426e0_1 * other, R8uV004426e0_2 * third);
void r8u_fn_00442718(R8uV00442718_0 * self, R8uV00442718_1 * other, R8uV00442718_2 * third);
void r8u_fn_00442744(R8uV00442744_0 * self, R8uV00442744_1 * other, R8uV00442744_2 * third);
void * r8u_fn_00442854(R8uV00442854_1 * value, R8uV00442854_2 * other, R8uV00442854_4 * value3);
void r8u_fn_004428e4(R8uV004428e4_0 * self, R8uV004428e4_1 * other, R8uV004428e4_0 * third);
void r8u_fn_00442a5c(R8uV00442a5c_0 * self, R8uV00442a5c_1 * other, R8uV00442a5c_0 * third);
void * r8u_fn_00442cb0(R8uV00442cb0_1 * value, R8uV00442cb0_2 * other, R8uV00442cb0_4 * value3);
void r8u_fn_00442dac(u32 value, s16 value2);
s32 r8u_fn_00442ddc(R8uV00442ddc_0 * value, s32 value2);
void * r8u_fn_00442e38(R8uV00442e38_2 * self, R8uV00442e38_2 * other, R8uV00442e38_0 * third);
void * r8u_fn_00443034(R8uV00443034_0 * self, R8uV00443034_0 * other, R8uV00443034_1 * third);
void * r8u_fn_004430b4(R8uV004430b4_0 * self, R8uV004430b4_0 * other, R8uV004430b4_1 * third);
void * r8u_fn_00443104(R8uV00443104_0 * self, R8uV00443104_0 * other, R8uV00443104_1 * third);
s32 r8u_fn_00443150(R8uV00443150_0 * value, s32 value2);
s32 r8u_fn_004431ac(R8uV004431ac_0 * value, s32 value2);
void * r8u_fn_00443208(R8uV00443208_2 * self, R8uV00443208_2 * other, R8uV00443208_0 * third);

#endif

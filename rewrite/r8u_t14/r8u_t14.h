#ifndef R8U_T14_H
#define R8U_T14_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV0046bde4_0 R8uV0046bde4_0;
struct R8uV0046bde4_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 pad_1c[4];
    u32 f_20;
    u32 f_24;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046be54_0 R8uV0046be54_0;
struct R8uV0046be54_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046bf80_0 R8uV0046bf80_0;
struct R8uV0046bf80_0 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u8 pad_8[108];
    u32 f_74;
    u8 f_78;
    u8 f_79;
    u8 pad_7a[2];
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u32 f_88;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046c8e8_0 R8uV0046c8e8_0;
struct R8uV0046c8e8_0 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u8 pad_8[108];
    u32 f_74;
    u8 f_78;
    u8 f_79;
    u8 pad_7a[2];
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u32 f_88;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046ebf8_0 R8uV0046ebf8_0;
struct R8uV0046ebf8_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046eecc_0 R8uV0046eecc_0;
struct R8uV0046eecc_0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046f24c_0 R8uV0046f24c_0;
struct R8uV0046f24c_0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004707b4_0 R8uV004707b4_0;
struct R8uV004707b4_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004707e8_0 R8uV004707e8_0;
struct R8uV004707e8_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0047081c_0 R8uV0047081c_0;
struct R8uV0047081c_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00470850_0 R8uV00470850_0;
struct R8uV00470850_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00470968_0 R8uV00470968_0;
struct R8uV00470968_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0047099c_0 R8uV0047099c_0;
struct R8uV0047099c_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004709d0_0 R8uV004709d0_0;
struct R8uV004709d0_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));

void r8u_fn_0046bde4(R8uV0046bde4_0 * self, u32 value2);
void r8u_fn_0046be54(R8uV0046be54_0 * self);
void r8u_fn_0046bf80(R8uV0046bf80_0 * self);
void r8u_fn_0046c8e8(R8uV0046c8e8_0 * self, u32 value2);
void r8u_fn_0046ebf8(R8uV0046ebf8_0 * self);
u32 r8u_fn_0046ec44(u32 value, s32 value2);
void * r8u_fn_0046eecc(R8uV0046eecc_0 * self);
void * r8u_fn_0046f24c(R8uV0046f24c_0 * self);
u32 r8u_fn_0046fcf4(u32 value, u32 value2, u32 value3);
u32 r8u_fn_0046fd44(u32 value, u32 value2, u32 value3);
u32 r8u_fn_0046fd94(u32 value, u32 value2, u32 value3);
u32 r8u_fn_0046fde4(u32 value, u32 value2, u32 value3);
u32 r8u_fn_0046fe34(u32 value, u32 value2, u32 value3);
void *r8u_fn_004707b4(R8uV004707b4_0 * self, u32 value2, s8 value3, u32 value4);
void *r8u_fn_004707e8(R8uV004707e8_0 * self, u32 value2, s32 value3_word, u32 value4);
void *r8u_fn_0047081c(R8uV0047081c_0 * self, u32 value2);
void *r8u_fn_00470850(R8uV00470850_0 * self, u32 value2);
void *r8u_fn_00470968(R8uV00470968_0 * self, u32 value2, u32 value3, u32 value4);
void *r8u_fn_0047099c(R8uV0047099c_0 * self, s32 value2, s32 value3, u32 value4);
void *r8u_fn_004709d0(R8uV004709d0_0 * self, s32 value2, s32 value3, u32 value4);

#endif

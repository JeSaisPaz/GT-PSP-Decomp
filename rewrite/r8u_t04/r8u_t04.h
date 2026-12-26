#ifndef R8U_T04_H
#define R8U_T04_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

typedef struct R8uV00439988_0 R8uV00439988_0;
struct R8uV00439988_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00439aa0_0 R8uV00439aa0_0;
struct R8uV00439aa0_0 {
    u16 f_0;
    u16 f_2;
    u16 f_4;
    u16 f_6;
    u16 f_8;
    u8 pad_a[6];
    u16 f_10;
    u16 f_12;
    u16 f_14;
    u16 f_16;
    u16 f_18;
    u16 f_1a;
    u8 pad_1c[15740];
    u16 f_3d98;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00439b68_0 R8uV00439b68_0;
struct R8uV00439b68_0 {
    s16 f_0;
    s16 f_2;
    s16 f_4;
    u8 pad_6[2];
    s16 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00439cc4_0 R8uV00439cc4_0;
struct R8uV00439cc4_0 {
    u8 pad_0[4];
    s32 f_4;
    s32 f_8;
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00439f3c_0 R8uV00439f3c_0;
struct R8uV00439f3c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    u32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00439f88_0 R8uV00439f88_0;
struct R8uV00439f88_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043a010_0 R8uV0043a010_0;
struct R8uV0043a010_0 {
    u8 pad_0[12];
    u32 f_c;
    u8 pad_10[8];
    u32 f_18;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043a24c_0 R8uV0043a24c_0;
struct R8uV0043a24c_0 {
    u8 pad_0[4];
    s32 f_4;
    s32 f_8;
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043a8dc_0 R8uV0043a8dc_0;
struct R8uV0043a8dc_0 {
    u32 f_0;
    float f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043ab40_0 R8uV0043ab40_0;
typedef struct R8uV0043ab40_1 R8uV0043ab40_1;
struct R8uV0043ab40_0 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0043ab40_1 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043ad78_0 R8uV0043ad78_0;
typedef struct R8uV0043ad78_1 R8uV0043ad78_1;
struct R8uV0043ad78_0 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0043ad78_1 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043b524_0 R8uV0043b524_0;
struct R8uV0043b524_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043b598_0 R8uV0043b598_0;
struct R8uV0043b598_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043b7a8_0 R8uV0043b7a8_0;
struct R8uV0043b7a8_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043b8ec_0 R8uV0043b8ec_0;
struct R8uV0043b8ec_0 {
    u8 pad_0[64];
    s32 f_40;
    u32 f_44;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043bb5c_0 R8uV0043bb5c_0;
typedef struct R8uV0043bb5c_1 R8uV0043bb5c_1;
struct R8uV0043bb5c_0 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0043bb5c_1 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043bdc4_0 R8uV0043bdc4_0;
struct R8uV0043bdc4_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));

void r8u_fn_00439988(R8uV00439988_0 * self);
void r8u_fn_00439aa0(R8uV00439aa0_0 * self);
void r8u_fn_00439b24(u32 value, s32 value2);
void * r8u_fn_00439b68(R8uV00439b68_0 * self);
u32 r8u_fn_00439cc4(R8uV00439cc4_0 * value, s32 value2);
void r8u_fn_00439ecc(s32 value);
void r8u_fn_00439f3c(R8uV00439f3c_0 * self, u32 value2, u32 value3_word);
void r8u_fn_00439f88(R8uV00439f88_0 * self, u32 value2, u32 value3);
u32 r8u_fn_0043a010(R8uV0043a010_0 * value);
u32 r8u_fn_0043a24c(R8uV0043a24c_0 * value, u32 value2);
void r8u_fn_0043a8dc(R8uV0043a8dc_0 * self, R8uV0043a8dc_0 * other);
void * r8u_fn_0043ab40(R8uV0043ab40_0 * self, R8uV0043ab40_0 * other, R8uV0043ab40_1 * third);
void r8u_fn_0043ad78(R8uV0043ad78_0 * self, u32 * other);
void r8u_fn_0043b524(R8uV0043b524_0 * self);
s32 r8u_fn_0043b598(R8uV0043b598_0 * value, s32 value2, s32 value3);
void r8u_fn_0043b7a8(R8uV0043b7a8_0 * self);
void r8u_fn_0043b8ec(u32 value, R8uV0043b8ec_0 * value2);
float r8u_fn_0043bb5c(R8uV0043bb5c_0 * self, R8uV0043bb5c_1 * other);
s32 r8u_fn_0043bd78(s32 value, s32 value2, u32 value3, u32 value4);
void * r8u_fn_0043bdc4(u32 * self, void * value2, R8uV0043bdc4_0 * third);

#endif

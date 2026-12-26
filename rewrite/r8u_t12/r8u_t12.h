#ifndef R8U_T12_H
#define R8U_T12_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV00454d98_0 R8uV00454d98_0;
typedef struct R8uV00454d98_1 R8uV00454d98_1;
struct R8uV00454d98_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454d98_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454d98_1 {
    u8 pad_0[17];
    s8 f_11;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454da4_0 R8uV00454da4_0;
typedef struct R8uV00454da4_1 R8uV00454da4_1;
struct R8uV00454da4_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454da4_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454da4_1 {
    u8 pad_0[18];
    s8 f_12;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454db0_0 R8uV00454db0_0;
typedef struct R8uV00454db0_1 R8uV00454db0_1;
struct R8uV00454db0_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454db0_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454db0_1 {
    u8 pad_0[44];
    u32 f_2c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454dbc_0 R8uV00454dbc_0;
typedef struct R8uV00454dbc_1 R8uV00454dbc_1;
struct R8uV00454dbc_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454dbc_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454dbc_1 {
    u8 pad_0[48];
    u32 f_30;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454df8_0 R8uV00454df8_0;
typedef struct R8uV00454df8_1 R8uV00454df8_1;
struct R8uV00454df8_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454df8_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454df8_1 {
    u8 pad_0[52];
    u32 f_34;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454e34_0 R8uV00454e34_0;
struct R8uV00454e34_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u8 pad_c[8];
    u32 f_14;
    u8 pad_18[4];
    u32 f_1c;
    u8 pad_20[4];
    u32 f_24;
    u8 pad_28[27];
    s8 f_43;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454ebc_0 R8uV00454ebc_0;
struct R8uV00454ebc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u8 pad_c[8];
    u32 f_14;
    u8 pad_18[4];
    u32 f_1c;
    u8 pad_20[4];
    u32 f_24;
    u8 pad_28[27];
    s8 f_43;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454fd4_0 R8uV00454fd4_0;
struct R8uV00454fd4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u8 pad_c[8];
    u32 f_14;
    u8 pad_18[4];
    u32 f_1c;
    u8 pad_20[4];
    u32 f_24;
    u8 pad_28[27];
    s8 f_43;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045505c_0 R8uV0045505c_0;
struct R8uV0045505c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u8 pad_c[8];
    u32 f_14;
    u8 pad_18[4];
    u32 f_1c;
    u8 pad_20[4];
    u32 f_24;
    u8 pad_28[27];
    s8 f_43;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004555a4_0 R8uV004555a4_0;
typedef struct R8uV004555a4_1 R8uV004555a4_1;
struct R8uV004555a4_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV004555a4_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV004555a4_1 {
    u8 pad_0[36];
    s8 f_24;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004555b0_0 R8uV004555b0_0;
typedef struct R8uV004555b0_1 R8uV004555b0_1;
struct R8uV004555b0_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV004555b0_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV004555b0_1 {
    u8 pad_0[37];
    s8 f_25;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004555bc_0 R8uV004555bc_0;
struct R8uV004555bc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u8 pad_c[8];
    u32 f_14;
    u8 pad_18[4];
    u32 f_1c;
    u8 pad_20[68];
    s8 f_64;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00455630_0 R8uV00455630_0;
struct R8uV00455630_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u8 pad_c[8];
    u32 f_14;
    u8 pad_18[4];
    u32 f_1c;
    u8 pad_20[68];
    s8 f_64;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00455e34_1 R8uV00455e34_1;
struct R8uV00455e34_1 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004567b0_1 R8uV004567b0_1;
struct R8uV004567b0_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045686c_1 R8uV0045686c_1;
struct R8uV0045686c_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045697c_0 R8uV0045697c_0;
struct R8uV0045697c_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00456b38_0 R8uV00456b38_0;
struct R8uV00456b38_0 {
    s8 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00459248_0 R8uV00459248_0;
struct R8uV00459248_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00459858_0 R8uV00459858_0;
struct R8uV00459858_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));

s32 r8u_fn_00454d98(R8uV00454d98_0 * value);
s32 r8u_fn_00454da4(R8uV00454da4_0 * value);
u32 r8u_fn_00454db0(R8uV00454db0_0 * value);
u32 r8u_fn_00454dbc(R8uV00454dbc_0 * value);
u32 r8u_fn_00454df8(R8uV00454df8_0 * value);
void r8u_fn_00454e34(R8uV00454e34_0 * self);
void r8u_fn_00454ebc(R8uV00454ebc_0 * self);
void r8u_fn_00454fd4(R8uV00454fd4_0 * self);
void r8u_fn_0045505c(R8uV0045505c_0 * self);
s32 r8u_fn_004555a4(R8uV004555a4_0 * value);
s32 r8u_fn_004555b0(R8uV004555b0_0 * value);
void r8u_fn_004555bc(R8uV004555bc_0 * self);
void r8u_fn_00455630(R8uV00455630_0 * self);
void r8u_fn_00455e34(u32 value, u32 value2, u32 value3, s8 value4, u32 value5, void * value6, s32 value7, R8uV00455e34_1 * arg_ptr_7);
void r8u_fn_004567b0(R8uV004567b0_1 * self, u32 value2, u32 value3);
void r8u_fn_0045686c(R8uV0045686c_1 * self, u32 value2, u32 value3);
u32 r8u_fn_0045697c(R8uV0045697c_0 * self, u32 value2, s32 value3);
u32 r8u_fn_00456b38(u32 value, R8uV00456b38_0 * other, R8uV00456b38_0 * third);
void r8u_fn_00459248(R8uV00459248_0 * self, s32 value2);
void r8u_fn_00459858(R8uV00459858_0 * self, s32 value2);

#endif

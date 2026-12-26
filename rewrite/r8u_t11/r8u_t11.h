#ifndef R8U_T11_H
#define R8U_T11_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV0044edb8_0 R8uV0044edb8_0;
typedef struct R8uV0044edb8_1 R8uV0044edb8_1;
typedef struct R8uV0044edb8_2 R8uV0044edb8_2;
typedef struct R8uV0044edb8_3 R8uV0044edb8_3;
struct R8uV0044edb8_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044edb8_1 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044edb8_2 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044edb8_3 {
    float f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044fcc4_0 R8uV0044fcc4_0;
struct R8uV0044fcc4_0 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044fcdc_0 R8uV0044fcdc_0;
struct R8uV0044fcdc_0 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00450880_0 R8uV00450880_0;
struct R8uV00450880_0 {
    u8 pad_0[116];
    s8 f_74;
    u8 f_75;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00450cfc_0 R8uV00450cfc_0;
struct R8uV00450cfc_0 {
    u8 pad_0[16];
    u32 f_10;
    u32 f_14;
    u8 pad_18[96];
    s32 f_78;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00450d44_0 R8uV00450d44_0;
struct R8uV00450d44_0 {
    u8 pad_0[120];
    u32 f_78;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00450d74_0 R8uV00450d74_0;
struct R8uV00450d74_0 {
    u8 pad_0[16];
    u32 f_10;
    u32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00450d80_0 R8uV00450d80_0;
struct R8uV00450d80_0 {
    u8 pad_0[20];
    u32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00451090_0 R8uV00451090_0;
struct R8uV00451090_0 {
    u8 pad_0[116];
    u8 f_74;
    u8 f_75;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00451664_0 R8uV00451664_0;
struct R8uV00451664_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    GT_PTR32(void) f_8;
    u8 pad_c[108];
    u32 f_78;
    u8 f_7c;
    u8 f_7d;
    u8 pad_7e[2];
    u32 f_80;
    u32 f_84;
    u32 f_88;
    u32 f_8c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00451c74_0 R8uV00451c74_0;
struct R8uV00451c74_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    GT_PTR32(void) f_8;
    u8 pad_c[108];
    u32 f_78;
    u8 f_7c;
    u8 f_7d;
    u8 pad_7e[2];
    u32 f_80;
    u32 f_84;
    u32 f_88;
    u32 f_8c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454b00_0 R8uV00454b00_0;
typedef struct R8uV00454b00_1 R8uV00454b00_1;
struct R8uV00454b00_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454b00_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454b00_1 {
    u8 pad_0[17];
    s8 f_11;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454b0c_0 R8uV00454b0c_0;
typedef struct R8uV00454b0c_1 R8uV00454b0c_1;
struct R8uV00454b0c_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454b0c_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454b0c_1 {
    u8 pad_0[18];
    s8 f_12;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454b18_0 R8uV00454b18_0;
typedef struct R8uV00454b18_1 R8uV00454b18_1;
struct R8uV00454b18_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454b18_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454b18_1 {
    u8 pad_0[44];
    u32 f_2c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454b24_0 R8uV00454b24_0;
typedef struct R8uV00454b24_1 R8uV00454b24_1;
struct R8uV00454b24_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454b24_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454b24_1 {
    u8 pad_0[48];
    u32 f_30;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00454b60_0 R8uV00454b60_0;
typedef struct R8uV00454b60_1 R8uV00454b60_1;
struct R8uV00454b60_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV00454b60_1) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00454b60_1 {
    u8 pad_0[52];
    u32 f_34;
} __attribute__((packed, aligned(4)));

void r8u_fn_0044edb8(R8uV0044edb8_0 * self, R8uV0044edb8_1 * other, R8uV0044edb8_2 * third, R8uV0044edb8_3 * fourth);
void r8u_fn_0044fcc4(s32 value, R8uV0044fcc4_0 * other);
void r8u_fn_0044fcdc(s32 value, R8uV0044fcdc_0 * other);
s32 r8u_fn_00450880(R8uV00450880_0 * value);
void r8u_fn_00450cfc(R8uV00450cfc_0 * value, u32 value2);
u32 r8u_fn_00450d44(R8uV00450d44_0 * value, u32 value2);
void r8u_fn_00450d74(R8uV00450d74_0 * value, u32 value2);
void r8u_fn_00450d80(R8uV00450d80_0 * value, u32 value2);
s32 r8u_fn_00451090(R8uV00451090_0 * value, u8 value2);
void r8u_fn_00451664(R8uV00451664_0 * self);
void r8u_fn_00451c74(R8uV00451c74_0 * self, u32 value2);
s32 r8u_fn_00454894(u32 value, s32 value2);
s32 r8u_fn_0045489c(u32 value, s32 value2, s32 value3, u32 value4);
s32 r8u_fn_004548cc(u32 value, s32 value2);
s32 r8u_fn_004548d4(u32 value, s32 value2, s32 value3, u32 value4, u32 value5);
s32 r8u_fn_00454b00(R8uV00454b00_0 * value);
s32 r8u_fn_00454b0c(R8uV00454b0c_0 * value);
u32 r8u_fn_00454b18(R8uV00454b18_0 * value);
u32 r8u_fn_00454b24(R8uV00454b24_0 * value);
u32 r8u_fn_00454b60(R8uV00454b60_0 * value);

#endif

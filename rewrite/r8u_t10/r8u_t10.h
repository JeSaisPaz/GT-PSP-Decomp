#ifndef R8U_T10_H
#define R8U_T10_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

typedef struct R8uV0044b0a8_0 R8uV0044b0a8_0;
typedef struct R8uV0044b0a8_1 R8uV0044b0a8_1;
struct R8uV0044b0a8_0 {
    u8 pad_0[8];
    s16 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0044b0a8_1 {
    s32 f_0;
    s32 f_4;
    u8 pad_8[8];
    s32 f_10;
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b134_0 R8uV0044b134_0;
typedef struct R8uV0044b134_1 R8uV0044b134_1;
struct R8uV0044b134_0 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0044b134_1 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b17c_0 R8uV0044b17c_0;
typedef struct R8uV0044b17c_1 R8uV0044b17c_1;
struct R8uV0044b17c_0 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0044b17c_1 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b1b4_0 R8uV0044b1b4_0;
struct R8uV0044b1b4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b420_0 R8uV0044b420_0;
typedef struct R8uV0044b420_1 R8uV0044b420_1;
struct R8uV0044b420_0 {
    u8 pad_0[8];
    s32 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0044b420_1 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[12];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b62c_0 R8uV0044b62c_0;
typedef struct R8uV0044b62c_1 R8uV0044b62c_1;
typedef struct R8uV0044b62c_2 R8uV0044b62c_2;
typedef struct R8uV0044b62c_3 R8uV0044b62c_3;
struct R8uV0044b62c_0 {
    u8 pad_0[8];
    u32 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0044b62c_1 {
    u8 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044b62c_2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0044b62c_3 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b694_0 R8uV0044b694_0;
typedef struct R8uV0044b694_1 R8uV0044b694_1;
typedef struct R8uV0044b694_2 R8uV0044b694_2;
typedef struct R8uV0044b694_3 R8uV0044b694_3;
typedef struct R8uV0044b694_4 R8uV0044b694_4;
typedef struct R8uV0044b694_5 R8uV0044b694_5;
struct R8uV0044b694_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV0044b694_5) f_8;
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044b694_1 {
    u8 pad_0[8];
    GT_PTR32(R8uV0044b694_4) f_8;
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044b694_2 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044b694_3 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044b694_4 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044b694_5 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b70c_0 R8uV0044b70c_0;
typedef struct R8uV0044b70c_1 R8uV0044b70c_1;
typedef struct R8uV0044b70c_2 R8uV0044b70c_2;
struct R8uV0044b70c_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV0044b70c_2) f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    u8 f_14;
} __attribute__((packed, aligned(4)));
struct R8uV0044b70c_1 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[12];
    s32 f_14;
} __attribute__((packed, aligned(4)));
struct R8uV0044b70c_2 {
    s32 f_0;
    s32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b94c_0 R8uV0044b94c_0;
typedef struct R8uV0044b94c_1 R8uV0044b94c_1;
struct R8uV0044b94c_0 {
    u8 pad_0[20];
    u8 f_14;
} __attribute__((packed, aligned(4)));
struct R8uV0044b94c_1 {
    u8 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b9a8_0 R8uV0044b9a8_0;
struct R8uV0044b9a8_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044cda8_0 R8uV0044cda8_0;
typedef struct R8uV0044cda8_1 R8uV0044cda8_1;
struct R8uV0044cda8_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0044cda8_1 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044ce40_0 R8uV0044ce40_0;
struct R8uV0044ce40_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044cea4_0 R8uV0044cea4_0;
struct R8uV0044cea4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044d2f4_0 R8uV0044d2f4_0;
struct R8uV0044d2f4_0 {
    u8 pad_0[8];
    GT_PTR32(R8uV0044d2f4_0) f_8;
    u32 f_c;
    u8 pad_10[4];
    s32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044e01c_0 R8uV0044e01c_0;
struct R8uV0044e01c_0 {
    u32 f_0;
    u8 pad_4[16];
    u32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044e4ec_0 R8uV0044e4ec_0;
struct R8uV0044e4ec_0 {
    u8 pad_0[8];
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044e910_0 R8uV0044e910_0;
typedef struct R8uV0044e910_1 R8uV0044e910_1;
typedef struct R8uV0044e910_2 R8uV0044e910_2;
typedef struct R8uV0044e910_3 R8uV0044e910_3;
struct R8uV0044e910_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044e910_1 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044e910_2 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044e910_3 {
    float f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044ea3c_0 R8uV0044ea3c_0;
typedef struct R8uV0044ea3c_1 R8uV0044ea3c_1;
typedef struct R8uV0044ea3c_2 R8uV0044ea3c_2;
typedef struct R8uV0044ea3c_3 R8uV0044ea3c_3;
struct R8uV0044ea3c_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044ea3c_1 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044ea3c_2 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044ea3c_3 {
    float f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044eb64_0 R8uV0044eb64_0;
typedef struct R8uV0044eb64_1 R8uV0044eb64_1;
typedef struct R8uV0044eb64_2 R8uV0044eb64_2;
typedef struct R8uV0044eb64_3 R8uV0044eb64_3;
struct R8uV0044eb64_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044eb64_1 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044eb64_2 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044eb64_3 {
    float f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044ec8c_0 R8uV0044ec8c_0;
typedef struct R8uV0044ec8c_1 R8uV0044ec8c_1;
typedef struct R8uV0044ec8c_2 R8uV0044ec8c_2;
typedef struct R8uV0044ec8c_3 R8uV0044ec8c_3;
struct R8uV0044ec8c_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044ec8c_1 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044ec8c_2 {
    float f_0;
} __attribute__((packed, aligned(4)));
struct R8uV0044ec8c_3 {
    float f_0;
} __attribute__((packed, aligned(4)));

u32 r8u_fn_0044b0a8(R8uV0044b0a8_0 * value, R8uV0044b0a8_1 * other);
void * r8u_fn_0044b134(R8uV0044b134_0 * self, R8uV0044b134_0 * other, R8uV0044b134_1 * third);
void * r8u_fn_0044b17c(R8uV0044b17c_0 * self, R8uV0044b17c_0 * other, R8uV0044b17c_1 * third);
void r8u_fn_0044b1b4(R8uV0044b1b4_0 * self);
s32 r8u_fn_0044b420(R8uV0044b420_0 * value, R8uV0044b420_1 * value2);
void r8u_fn_0044b62c(R8uV0044b62c_0 * value, R8uV0044b62c_1 * other, R8uV0044b62c_2 * value3);
u32 r8u_fn_0044b694(R8uV0044b694_0 * value, R8uV0044b694_1 * value2);
u32 r8u_fn_0044b70c(R8uV0044b70c_0 * value, R8uV0044b70c_1 * value2);
void *r8u_fn_0044b94c(R8uV0044b94c_0 * value, R8uV0044b94c_1 * other, u32 value3);
void r8u_fn_0044b9a8(R8uV0044b9a8_0 * self);
void r8u_fn_0044cda8(R8uV0044cda8_1 * self, u32 value2, u32 value3, u32 value4);
void r8u_fn_0044ce40(R8uV0044ce40_0 * self);
void r8u_fn_0044cea4(R8uV0044cea4_0 * self);
void r8u_fn_0044d2f4(u32 value, R8uV0044d2f4_0 * value2);
u32 r8u_fn_0044e01c(u32 value, R8uV0044e01c_0 * other);
float r8u_fn_0044e4ec(R8uV0044e4ec_0 * value);
void r8u_fn_0044e910(R8uV0044e910_0 * self, R8uV0044e910_1 * other, R8uV0044e910_2 * third, R8uV0044e910_3 * fourth);
void r8u_fn_0044ea3c(R8uV0044ea3c_0 * self, R8uV0044ea3c_1 * other, R8uV0044ea3c_2 * third, R8uV0044ea3c_3 * fourth);
void r8u_fn_0044eb64(R8uV0044eb64_0 * self, R8uV0044eb64_1 * other, R8uV0044eb64_2 * third, R8uV0044eb64_3 * fourth);
void r8u_fn_0044ec8c(R8uV0044ec8c_0 * self, R8uV0044ec8c_1 * other, R8uV0044ec8c_2 * third, R8uV0044ec8c_3 * fourth);

#endif

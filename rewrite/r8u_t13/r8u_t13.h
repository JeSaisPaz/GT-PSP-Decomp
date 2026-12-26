#ifndef R8U_T13_H
#define R8U_T13_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV00459b58_0 R8uV00459b58_0;
struct R8uV00459b58_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[4];
    GT_PTR32(void) f_10;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00459c90_0 R8uV00459c90_0;
struct R8uV00459c90_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[4];
    GT_PTR32(void) f_10;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00459cf8_0 R8uV00459cf8_0;
struct R8uV00459cf8_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[4];
    u32 f_10;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00459dd8_0 R8uV00459dd8_0;
struct R8uV00459dd8_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[4];
    u32 f_10;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045a0c8_0 R8uV0045a0c8_0;
struct R8uV0045a0c8_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045a120_1 R8uV0045a120_1;
struct R8uV0045a120_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045a1dc_1 R8uV0045a1dc_1;
struct R8uV0045a1dc_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045a298_0 R8uV0045a298_0;
struct R8uV0045a298_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045a450_0 R8uV0045a450_0;
struct R8uV0045a450_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045b858_0 R8uV0045b858_0;
struct R8uV0045b858_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045b8a8_1 R8uV0045b8a8_1;
struct R8uV0045b8a8_1 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0045b9a8_1 R8uV0045b9a8_1;
struct R8uV0045b9a8_1 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046a03c_0 R8uV0046a03c_0;
typedef struct R8uV0046a03c_1 R8uV0046a03c_1;
struct R8uV0046a03c_0 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0046a03c_1 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046adbc_0 R8uV0046adbc_0;
typedef struct R8uV0046adbc_1 R8uV0046adbc_1;
struct R8uV0046adbc_0 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV0046adbc_1 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046b4cc_0 R8uV0046b4cc_0;
struct R8uV0046b4cc_0 {
    u8 pad_0[32];
    u32 f_20;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046b530_0 R8uV0046b530_0;
struct R8uV0046b530_0 {
    u8 pad_0[32];
    u32 f_20;
    u32 f_24;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046b660_0 R8uV0046b660_0;
struct R8uV0046b660_0 {
    u8 pad_0[32];
    u32 f_20;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046b6b4_0 R8uV0046b6b4_0;
typedef struct R8uV0046b6b4_1 R8uV0046b6b4_1;
struct R8uV0046b6b4_0 {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    s32 f_c;
    s32 f_10;
    s32 f_14;
    s32 f_18;
    s32 f_1c;
} __attribute__((packed, aligned(4)));
struct R8uV0046b6b4_1 {
    u8 pad_0[32];
    u32 f_20;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046b78c_0 R8uV0046b78c_0;
struct R8uV0046b78c_0 {
    u8 pad_0[32];
    u32 f_20;
    u32 f_24;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0046b7e8_0 R8uV0046b7e8_0;
struct R8uV0046b7e8_0 {
    u8 pad_0[32];
    u32 f_20;
} __attribute__((packed, aligned(4)));

void r8u_fn_00459b58(R8uV00459b58_0 * self, s32 value2);
void r8u_fn_00459c90(R8uV00459c90_0 * self, u32 value2, s32 value3);
void r8u_fn_00459cf8(R8uV00459cf8_0 * self, u32 value2, u32 value3, s32 value4);
void r8u_fn_00459dd8(R8uV00459dd8_0 * self, u32 value2, u32 value3, s32 value4);
s32 r8u_fn_0045a0c8(R8uV0045a0c8_0 * self, s32 value2);
void r8u_fn_0045a120(R8uV0045a120_1 * self, u32 value2, u32 value3);
void r8u_fn_0045a1dc(R8uV0045a1dc_1 * self, u32 value2, u32 value3);
s32 r8u_fn_0045a298(R8uV0045a298_0 * self, s32 value2);
u32 r8u_fn_0045a450(R8uV0045a450_0 * self, u32 value2, s32 value3);
void r8u_fn_0045b858(u32 value, s8 value2, u32 value3, u32 value4, u32 value5, u32 value6, R8uV0045b858_0 * arg_ptr_6);
void r8u_fn_0045b8a8(R8uV0045b8a8_1 * self, u32 value2, s32 value3);
void r8u_fn_0045b9a8(R8uV0045b9a8_1 * self, u32 value2, s32 value3);
u64 r8u_fn_0046a03c(u32 value, R8uV0046a03c_0 * other, R8uV0046a03c_1 * third, void *object4, void *object5, void *object6);
u64 r8u_fn_0046adbc(u32 value, R8uV0046adbc_0 * other, R8uV0046adbc_1 * third, void *object4, void *object5, void *object6);
u32 r8u_fn_0046b4cc(R8uV0046b4cc_0 * value, u32 value2, u32 value3);
u32 r8u_fn_0046b530(R8uV0046b530_0 * value);
u32 r8u_fn_0046b660(R8uV0046b660_0 * value, s32 value2);
void * r8u_fn_0046b6b4(R8uV0046b6b4_0 * self, R8uV0046b6b4_1 * value2, u32 value3, u32 value4, s32 value5);
u32 r8u_fn_0046b78c(R8uV0046b78c_0 * value, s32 value2);
u32 r8u_fn_0046b7e8(R8uV0046b7e8_0 * value);

#endif

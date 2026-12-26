#ifndef R8U_T05_H
#define R8U_T05_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

typedef struct R8uV0043c904_0 R8uV0043c904_0;
typedef struct R8uV0043c904_1 R8uV0043c904_1;
struct R8uV0043c904_0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0043c904_1 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043cb10_0 R8uV0043cb10_0;
struct R8uV0043cb10_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043cc04_0 R8uV0043cc04_0;
struct R8uV0043cc04_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043ccf8_0 R8uV0043ccf8_0;
struct R8uV0043ccf8_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043e30c_0 R8uV0043e30c_0;
struct R8uV0043e30c_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043e398_0 R8uV0043e398_0;
struct R8uV0043e398_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004420e4_0 R8uV004420e4_0;
typedef struct R8uV004420e4_1 R8uV004420e4_1;
struct R8uV004420e4_0 {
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
struct R8uV004420e4_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00442184_0 R8uV00442184_0;
typedef struct R8uV00442184_1 R8uV00442184_1;
typedef struct R8uV00442184_2 R8uV00442184_2;
struct R8uV00442184_0 {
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
struct R8uV00442184_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV00442184_2 {
    float f_0;
    float f_4;
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044224c_0 R8uV0044224c_0;
typedef struct R8uV0044224c_1 R8uV0044224c_1;
typedef struct R8uV0044224c_2 R8uV0044224c_2;
struct R8uV0044224c_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044224c_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
struct R8uV0044224c_2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044236c_0 R8uV0044236c_0;
typedef struct R8uV0044236c_1 R8uV0044236c_1;
struct R8uV0044236c_0 {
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
struct R8uV0044236c_1 {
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
typedef struct R8uV004424bc_0 R8uV004424bc_0;
typedef struct R8uV004424bc_1 R8uV004424bc_1;
struct R8uV004424bc_0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
} __attribute__((packed, aligned(4)));
struct R8uV004424bc_1 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
} __attribute__((packed, aligned(4)));

void r8u_fn_0043c904(R8uV0043c904_0 * self, R8uV0043c904_0 * other, R8uV0043c904_1 * third);
void * r8u_fn_0043cb10(u32 * self, void * value2, R8uV0043cb10_0 * third);
void * r8u_fn_0043cc04(u32 * self, void * value2, R8uV0043cc04_0 * third);
void * r8u_fn_0043ccf8(u32 * self, void * value2, R8uV0043ccf8_0 * third);
void * r8u_fn_0043e30c(u32 * self, void * value2, R8uV0043e30c_0 * third);
void * r8u_fn_0043e398(u32 * self, void * value2, R8uV0043e398_0 * third);
s32 r8u_fn_00440558(s32 value);
s32 r8u_fn_004405a0(s32 value);
void * r8u_fn_0044062c(void);
void * r8u_fn_00440884(void);
void * r8u_fn_00440a58(void);
void * r8u_fn_00440cd8(void);
void * r8u_fn_00441068(void);
void * r8u_fn_00441270(void);
void * r8u_fn_004414d0(void);
void r8u_fn_004420e4(R8uV004420e4_0 * self, R8uV004420e4_1 * other);
void r8u_fn_00442184(R8uV00442184_0 * self, R8uV00442184_1 * other, R8uV00442184_2 * third);
void r8u_fn_0044224c(R8uV0044224c_0 * self, R8uV0044224c_1 * other, R8uV0044224c_2 * third);
void r8u_fn_0044236c(R8uV0044236c_0 * self, R8uV0044236c_1 * other);
void r8u_fn_004424bc(R8uV004424bc_0 * self, R8uV004424bc_1 * other);

#endif

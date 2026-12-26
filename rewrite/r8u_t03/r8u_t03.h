#ifndef R8U_T03_H
#define R8U_T03_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV004381f4_0 R8uV004381f4_0;
struct R8uV004381f4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    u32 f_14;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00438230_0 R8uV00438230_0;
struct R8uV00438230_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004382fc_0 R8uV004382fc_0;
struct R8uV004382fc_0 {
    u8 pad_0[12];
    u32 f_c;
    u8 pad_10[8];
    u32 f_18;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004383c8_0 R8uV004383c8_0;
struct R8uV004383c8_0 {
    u8 pad_0[4];
    s32 f_4;
    s32 f_8;
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00438418_0 R8uV00438418_0;
struct R8uV00438418_0 {
    u8 pad_0[4];
    s32 f_4;
    s32 f_8;
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004384e0_0 R8uV004384e0_0;
struct R8uV004384e0_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043857c_0 R8uV0043857c_0;
struct R8uV0043857c_0 {
    u8 pad_0[8];
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004385a0_0 R8uV004385a0_0;
struct R8uV004385a0_0 {
    u8 pad_0[8];
    float f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004385c8_0 R8uV004385c8_0;
struct R8uV004385c8_0 {
    u8 pad_0[4];
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004385d0_0 R8uV004385d0_0;
struct R8uV004385d0_0 {
    u8 pad_0[4];
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004385d8_0 R8uV004385d8_0;
struct R8uV004385d8_0 {
    u8 pad_0[4];
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00438740_0 R8uV00438740_0;
struct R8uV00438740_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[244];
    GT_PTR32(void) f_f8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00438784_0 R8uV00438784_0;
struct R8uV00438784_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[244];
    GT_PTR32(void) f_f8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00438800_0 R8uV00438800_0;
typedef struct R8uV00438800_1 R8uV00438800_1;
struct R8uV00438800_0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00438800_1 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00438e88_0 R8uV00438e88_0;
struct R8uV00438e88_0 {
    u8 pad_0[4];
    s32 f_4;
    s32 f_8;
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043902c_0 R8uV0043902c_0;
struct R8uV0043902c_0 {
    u8 pad_0[12];
    u32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00439680_0 R8uV00439680_0;
struct R8uV00439680_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00439818_0 R8uV00439818_0;
struct R8uV00439818_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));

void r8u_fn_004381f4(R8uV004381f4_0 * self, u32 value2, u32 value3_word);
void r8u_fn_00438230(R8uV00438230_0 * self, u32 value2, u32 value3);
u32 r8u_fn_004382fc(R8uV004382fc_0 * value);
u32 r8u_fn_004383c8(R8uV004383c8_0 * value, s32 value2);
u32 r8u_fn_00438418(R8uV00438418_0 * value, u32 value2);
void r8u_fn_004384e0(R8uV004384e0_0 * self, u32 value2, u32 value3);
void r8u_fn_0043857c(float value_f, R8uV0043857c_0 * value2);
float r8u_fn_004385a0(R8uV004385a0_0 * value);
void r8u_fn_004385c8(R8uV004385c8_0 * value, u32 value2);
u32 r8u_fn_004385d0(R8uV004385d0_0 * value);
u32 r8u_fn_004385d8(R8uV004385d8_0 * value);
u32 r8u_fn_00438740(R8uV00438740_0 * self);
void r8u_fn_00438784(R8uV00438784_0 * self);
void * r8u_fn_00438800(R8uV00438800_0 * self, R8uV00438800_0 * other, R8uV00438800_1 * third);
void r8u_fn_00438b2c(u32 value, s32 value2);
u32 r8u_fn_00438e88(R8uV00438e88_0 * value, u32 value2);
u32 r8u_fn_0043902c(R8uV0043902c_0 * value);
void r8u_fn_004394f8(u32 value, s32 value2);
void r8u_fn_00439680(R8uV00439680_0 * self);
void r8u_fn_00439818(R8uV00439818_0 * self);

#endif

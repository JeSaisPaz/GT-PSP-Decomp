#ifndef R8U_T02_H
#define R8U_T02_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV0042c4fc_0 R8uV0042c4fc_0;
struct R8uV0042c4fc_0 {
    u8 pad_0[12];
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0042c540_0 R8uV0042c540_0;
struct R8uV0042c540_0 {
    u8 pad_0[12];
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0042ccc8_0 R8uV0042ccc8_0;
struct R8uV0042ccc8_0 {
    u8 pad_0[12];
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0042ccf8_0 R8uV0042ccf8_0;
struct R8uV0042ccf8_0 {
    u8 pad_0[12];
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0042cd28_0 R8uV0042cd28_0;
struct R8uV0042cd28_0 {
    u8 pad_0[12];
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0043164c_0 R8uV0043164c_0;
typedef struct R8uV0043164c_1 R8uV0043164c_1;
struct R8uV0043164c_0 {
    u32 f_0;
    u8 pad_4[4];
    u8 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0043164c_1 {
    u32 f_0;
    u8 pad_4[4];
    u8 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00437db0_0 R8uV00437db0_0;
struct R8uV00437db0_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00437f2c_0 R8uV00437f2c_0;
struct R8uV00437f2c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} __attribute__((packed, aligned(4)));

u32 r8u_fn_0042c4fc(R8uV0042c4fc_0 * value);
void * r8u_fn_0042c534(void);
u32 r8u_fn_0042c540(R8uV0042c540_0 * value);
u32 r8u_fn_0042ccc8(R8uV0042ccc8_0 * value);
u32 r8u_fn_0042ccf8(R8uV0042ccf8_0 * value);
u32 r8u_fn_0042cd28(R8uV0042cd28_0 * value);
void *r8u_fn_0042d81c(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042d8a0(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042d920(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042d9a4(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042da28(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042daa8(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042db2c(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042dbb0(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042dc34(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042dcb8(u32 value, u32 value2, u32 value3);
void *r8u_fn_0042dd3c(u32 value, u32 value2, u32 value3);
void * r8u_fn_0043164c(R8uV0043164c_0 * self, R8uV0043164c_0 * other, R8uV0043164c_1 * third);
void r8u_fn_00437db0(R8uV00437db0_0 * self);
void r8u_fn_00437f2c(R8uV00437f2c_0 * self);

#endif

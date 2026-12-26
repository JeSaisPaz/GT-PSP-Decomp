#ifndef R8U_T09_H
#define R8U_T09_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV00448b8c_0 R8uV00448b8c_0;
struct R8uV00448b8c_0 {
    u8 pad_0[8];
    s32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00448b9c_0 R8uV00448b9c_0;
struct R8uV00448b9c_0 {
    u8 pad_0[8];
    s32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00448bc4_0 R8uV00448bc4_0;
typedef struct R8uV00448bc4_1 R8uV00448bc4_1;
struct R8uV00448bc4_0 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV00448bc4_1 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00449044_0 R8uV00449044_0;
struct R8uV00449044_0 {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00449058_0 R8uV00449058_0;
struct R8uV00449058_0 {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044923c_0 R8uV0044923c_0;
struct R8uV0044923c_0 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u8 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00449290_0 R8uV00449290_0;
typedef struct R8uV00449290_1 R8uV00449290_1;
struct R8uV00449290_0 {
    u8 pad_0[8];
    u32 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV00449290_1 {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044a7b0_0 R8uV0044a7b0_0;
struct R8uV0044a7b0_0 {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044a810_0 R8uV0044a810_0;
struct R8uV0044a810_0 {
    u8 pad_0[12];
    s32 f_c;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b068_0 R8uV0044b068_0;
typedef struct R8uV0044b068_1 R8uV0044b068_1;
struct R8uV0044b068_0 {
    u8 pad_0[8];
    s32 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV0044b068_1 {
    u8 pad_0[8];
    s32 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b07c_0 R8uV0044b07c_0;
struct R8uV0044b07c_0 {
    u8 pad_0[8];
    u16 f_8;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b08c_0 R8uV0044b08c_0;
struct R8uV0044b08c_0 {
    u8 pad_0[10];
    u16 f_a;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0044b094_0 R8uV0044b094_0;
typedef struct R8uV0044b094_1 R8uV0044b094_1;
struct R8uV0044b094_0 {
    u8 pad_0[10];
    s16 f_a;
} __attribute__((packed, aligned(4)));
struct R8uV0044b094_1 {
    u8 pad_0[10];
    s16 f_a;
} __attribute__((packed, aligned(4)));

void r8u_fn_00448b8c(u32 value, R8uV00448b8c_0 * value2);
void r8u_fn_00448b9c(u32 value, R8uV00448b9c_0 * value2);
void r8u_fn_00448bc4(u32 value, R8uV00448bc4_0 * other, R8uV00448bc4_1 * third);
void * r8u_fn_00448bd8(void);
void * r8u_fn_00448c3c(void);
void * r8u_fn_00448cb4(void);
void * r8u_fn_00448f18(void);
void * r8u_fn_00448f7c(void);
void * r8u_fn_00448fe0(void);
void * r8u_fn_00449044(R8uV00449044_0 * self);
void * r8u_fn_00449058(R8uV00449058_0 * self);
void * r8u_fn_0044918c(void);
void *r8u_fn_0044923c(R8uV0044923c_0 * self, u32 value2);
void * r8u_fn_00449290(R8uV00449290_1 * self);
void * r8u_fn_0044a7b0(R8uV0044a7b0_0 * self, u32 value2, u32 value3);
void r8u_fn_0044a810(R8uV0044a810_0 * value);
s32 r8u_fn_0044b068(R8uV0044b068_0 * value, R8uV0044b068_1 * value2);
u32 r8u_fn_0044b07c(R8uV0044b07c_0 * value);
u32 r8u_fn_0044b08c(R8uV0044b08c_0 * value);
s32 r8u_fn_0044b094(R8uV0044b094_0 * value, R8uV0044b094_1 * value2);

#endif

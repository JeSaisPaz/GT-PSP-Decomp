#ifndef R8U_T15_H
#define R8U_T15_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV00470a04_0 R8uV00470a04_0;
struct R8uV00470a04_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00470acc_0 R8uV00470acc_0;
struct R8uV00470acc_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004711b0_0 R8uV004711b0_0;
struct R8uV004711b0_0 {
    s32 f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV004726b4_0 R8uV004726b4_0;
struct R8uV004726b4_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0047271c_0 R8uV0047271c_0;
struct R8uV0047271c_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0047282c_0 R8uV0047282c_0;
struct R8uV0047282c_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00472aa4_0 R8uV00472aa4_0;
struct R8uV00472aa4_0 {
    u8 pad_0[120];
    u32 f_78;
    u32 f_7c;
    u8 f_80;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00472afc_0 R8uV00472afc_0;
struct R8uV00472afc_0 {
    u8 pad_0[120];
    u32 f_78;
    u8 pad_7c[4];
    u8 f_80;
    u8 pad_81[19];
    u32 f_94;
    u32 f_98;
    u32 f_9c;
    u32 f_a0;
} __attribute__((packed, aligned(4)));
typedef struct R8uV00474130_1 R8uV00474130_1;
struct R8uV00474130_1 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 pad_1c[16];
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u32 f_38;
    u32 f_3c;
    u32 f_40;
    u32 f_44;
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
    u32 f_5c;
    u32 f_60;
    u32 f_64;
    u32 f_68;
    u32 f_6c;
    u32 f_70;
    u32 f_74;
    u32 f_78;
    u8 pad_7c[5];
    u8 f_81;
    u8 f_82;
    u8 pad_83[9];
    u8 f_8c;
} __attribute__((packed, aligned(4)));

void *r8u_fn_00470a04(R8uV00470a04_0 * self, s32 value2, u32 value3);
void *r8u_fn_00470acc(R8uV00470acc_0 * self, u32 value2, u32 value3, u32 value4);
void r8u_fn_00470b00(u32 * self, u32 value2);
void *r8u_fn_00470f6c(u32 value, u32 value2);
void *r8u_fn_004711b0(R8uV004711b0_0 * self, s32 value2, u32 value3, s8 value4);
void *r8u_fn_0047146c(u32 value, u32 value2, u32 value3);
void *r8u_fn_00471c54(u32 value, u32 value2);
void *r8u_fn_004726b4(R8uV004726b4_0 * self, u32 value2, u32 value3, u32 value4);
void *r8u_fn_0047271c(R8uV0047271c_0 * self, u32 value2, u32 value3, u32 value4);
void *r8u_fn_0047282c(R8uV0047282c_0 * self, u32 value2, u32 value3, u32 value4);
void r8u_fn_00472aa4(R8uV00472aa4_0 * value);
void r8u_fn_00472afc(R8uV00472afc_0 * value);
void * r8u_fn_00474130(R8uV00474130_1 * value);
u32 r8u_fn_00475184(s32 value);
u32 r8u_fn_004751c0(s32 value);
u32 r8u_fn_004751fc(s32 value);
u32 r8u_fn_00475238(s32 value);
u32 r8u_fn_00475274(s32 value);
u32 r8u_fn_004752b0(s32 value);

#endif

/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 5 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B5_H
#define GT_R5U_B5_H
#include "../include/gt_types.h"

/* 0x0057318c list (next +0, object +4); object vtable methods used here. */
typedef struct R5uB5Vt_0057318c R5uB5Vt_0057318c;
typedef struct R5uB5Obj_0057318c R5uB5Obj_0057318c;
typedef struct R5uB5Node_0057318c R5uB5Node_0057318c;
typedef u32 (*GtFn_R5uB5Vt_0057318c_f_8)(R5uB5Obj_0057318c *);
typedef s32 (*GtFn_R5uB5Vt_0057318c_f_28)(R5uB5Obj_0057318c *, u32);
typedef s32 (*GtFn_R5uB5Vt_0057318c_f_34)(R5uB5Obj_0057318c *, u32, u32 *, u32 *);
typedef s32 (*GtFn_R5uB5Vt_0057318c_f_38)(R5uB5Obj_0057318c *, u8 *, u32, u32, u32);
struct R5uB5Vt_0057318c {
 u8 pad_0[8];
 GT_FNPTR32(GtFn_R5uB5Vt_0057318c_f_8) f_8;
 u8 pad_c[0x1c];
 GT_FNPTR32(GtFn_R5uB5Vt_0057318c_f_28) f_28;
 u8 pad_2c[8];
 GT_FNPTR32(GtFn_R5uB5Vt_0057318c_f_34) f_34;
 GT_FNPTR32(GtFn_R5uB5Vt_0057318c_f_38) f_38;
};
struct R5uB5Obj_0057318c { GT_PTR32(R5uB5Vt_0057318c) f_0; };
struct R5uB5Node_0057318c { GT_PTR32(R5uB5Node_0057318c) f_0; GT_PTR32(R5uB5Obj_0057318c) f_4; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB5Vt_0057318c, f_8) == 0x08, "R5uB5Vt_0057318c.f_8");
_Static_assert(offsetof(R5uB5Vt_0057318c, f_28) == 0x28, "R5uB5Vt_0057318c.f_28");
_Static_assert(offsetof(R5uB5Vt_0057318c, f_34) == 0x34, "R5uB5Vt_0057318c.f_34");
_Static_assert(offsetof(R5uB5Vt_0057318c, f_38) == 0x38, "R5uB5Vt_0057318c.f_38");
_Static_assert(sizeof(R5uB5Node_0057318c) == 8, "R5uB5Node_0057318c");
_Static_assert(offsetof(R5uB5Node_0057318c, f_4) == 4, "R5uB5Node_0057318c.f_4");
#endif

/* 0x002bc290: argument object with pointer at +8; inner call table at +0x130. */
typedef struct R5uB5Vt_002bc290 R5uB5Vt_002bc290;
typedef struct R5uB5Obj_002bc290 R5uB5Obj_002bc290;
typedef struct R5uB5Arg_002bc290 R5uB5Arg_002bc290;
typedef s32 (*GtFn_R5uB5Vt_002bc290_f_130)(u32);
struct R5uB5Vt_002bc290 {
 u8 pad_0[0x130];
 GT_FNPTR32(GtFn_R5uB5Vt_002bc290_f_130) f_130;
 u32 f_134;
};
struct R5uB5Arg_002bc290 { u32 f_0; u32 f_4; GT_PTR32(R5uB5Vt_002bc290) f_8; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB5Vt_002bc290, f_130) == 0x130, "R5uB5Vt_002bc290.f_130");
_Static_assert(offsetof(R5uB5Vt_002bc290, f_134) == 0x134, "R5uB5Vt_002bc290.f_134");
_Static_assert(offsetof(R5uB5Arg_002bc290, f_8) == 8, "R5uB5Arg_002bc290.f_8");
#endif

/* 0x002bc32c: caller object with vtable slot +8; local two-word init block. */
typedef struct R5uB5Vt_002bc32c R5uB5Vt_002bc32c;
typedef struct R5uB5Obj_002bc32c R5uB5Obj_002bc32c;
typedef struct R5uB5Local_002bc32c R5uB5Local_002bc32c;
typedef void (*GtFn_R5uB5Vt_002bc32c_f_8)(R5uB5Obj_002bc32c *, u32);
struct R5uB5Vt_002bc32c {
 u8 pad_0[8];
 GT_FNPTR32(GtFn_R5uB5Vt_002bc32c_f_8) f_8;
};
struct R5uB5Obj_002bc32c {
 GT_PTR32(R5uB5Vt_002bc32c) f_0;
 u32 f_4;
 s32 f_8;
 u8 f_c;
 u8 f_d;
};
struct R5uB5Local_002bc32c { u32 f_0; u32 f_4; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB5Vt_002bc32c, f_8) == 0x08, "R5uB5Vt_002bc32c.f_8");
_Static_assert(offsetof(R5uB5Obj_002bc32c, f_8) == 0x08, "R5uB5Obj_002bc32c.f_8");
_Static_assert(offsetof(R5uB5Obj_002bc32c, f_c) == 0x0c, "R5uB5Obj_002bc32c.f_c");
_Static_assert(offsetof(R5uB5Obj_002bc32c, f_d) == 0x0d, "R5uB5Obj_002bc32c.f_d");
#endif

/* 0x004fb98c / 0x004fb9c0 callback lists: head -> entry (fn +0, arg +4), next +8. */
typedef struct R5uB5CbEntry_004fb98c R5uB5CbEntry_004fb98c;
typedef struct R5uB5CbNode_004fb98c R5uB5CbNode_004fb98c;
typedef struct R5uB5CbEntry_004fb9c0 R5uB5CbEntry_004fb9c0;
typedef struct R5uB5CbNode_004fb9c0 R5uB5CbNode_004fb9c0;
typedef void (*GtFn_R5uB5CbEntry_004fb98c_f_0)(u32);
struct R5uB5CbEntry_004fb98c { GT_FNPTR32(GtFn_R5uB5CbEntry_004fb98c_f_0) f_0; u32 f_4; };
struct R5uB5CbNode_004fb98c { GT_PTR32(R5uB5CbEntry_004fb98c) f_0; u8 pad_4[4]; GT_PTR32(R5uB5CbNode_004fb98c) f_8; };
typedef void (*GtFn_R5uB5CbEntry_004fb9c0_f_0)(u32);
struct R5uB5CbEntry_004fb9c0 { GT_FNPTR32(GtFn_R5uB5CbEntry_004fb9c0_f_0) f_0; u32 f_4; };
struct R5uB5CbNode_004fb9c0 { GT_PTR32(R5uB5CbEntry_004fb9c0) f_0; u8 pad_4[4]; GT_PTR32(R5uB5CbNode_004fb9c0) f_8; };
#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R5uB5CbEntry_004fb98c) == 8, "R5uB5CbEntry_004fb98c");
_Static_assert(offsetof(R5uB5CbNode_004fb98c, f_8) == 8, "R5uB5CbNode_004fb98c.f_8");
_Static_assert(sizeof(R5uB5CbEntry_004fb9c0) == 8, "R5uB5CbEntry_004fb9c0");
_Static_assert(offsetof(R5uB5CbNode_004fb9c0, f_8) == 8, "R5uB5CbNode_004fb9c0.f_8");
#endif

/* 0x002bd654: array of 0x2c-byte elements, each starting with a vtable (+0). */
typedef struct R5uB5Vt_002bd654 R5uB5Vt_002bd654;
typedef struct R5uB5Elem_002bd654 R5uB5Elem_002bd654;
typedef struct R5uB5Arg_002bd654 R5uB5Arg_002bd654;
typedef void (*GtFn_R5uB5Vt_002bd654_f_24)(R5uB5Elem_002bd654 *);
struct R5uB5Vt_002bd654 {
 u8 pad_0[0x24];
 GT_FNPTR32(GtFn_R5uB5Vt_002bd654_f_24) f_24;
};
struct R5uB5Elem_002bd654 {
 GT_PTR32(R5uB5Vt_002bd654) f_0;
 u8 pad_4[4];
 s32 f_8;
 u8 pad_c[0x14];
 u32 f_20;
 u8 pad_24[8];
};
struct R5uB5Arg_002bd654 {
 u8 pad_0[0x38];
 GT_PTR32(R5uB5Elem_002bd654) f_38;
 u16 f_3c;
 u8 pad_3e[2];
 u32 f_40;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB5Vt_002bd654, f_24) == 0x24, "R5uB5Vt_002bd654.f_24");
_Static_assert(sizeof(R5uB5Elem_002bd654) == 0x2c, "R5uB5Elem_002bd654");
_Static_assert(offsetof(R5uB5Elem_002bd654, f_8) == 0x08, "R5uB5Elem_002bd654.f_8");
_Static_assert(offsetof(R5uB5Elem_002bd654, f_20) == 0x20, "R5uB5Elem_002bd654.f_20");
_Static_assert(offsetof(R5uB5Arg_002bd654, f_38) == 0x38, "R5uB5Arg_002bd654.f_38");
_Static_assert(offsetof(R5uB5Arg_002bd654, f_3c) == 0x3c, "R5uB5Arg_002bd654.f_3c");
_Static_assert(offsetof(R5uB5Arg_002bd654, f_40) == 0x40, "R5uB5Arg_002bd654.f_40");
#endif

/* 0x002c8640: object with lock at +0x60, byte +0x8d, result word +0x90. */
typedef struct R5uB5Vt_002c8640 R5uB5Vt_002c8640;
typedef struct R5uB5Obj_002c8640 R5uB5Obj_002c8640;
typedef struct R5uB5Holder_002c86b4 R5uB5Holder_002c86b4;
typedef void (*GtFn_R5uB5Vt_002c8640_f_20)(R5uB5Obj_002c8640 *);
struct R5uB5Vt_002c8640 {
 u8 pad_0[0x20];
 GT_FNPTR32(GtFn_R5uB5Vt_002c8640_f_20) f_20;
};
struct R5uB5Obj_002c8640 {
 GT_PTR32(R5uB5Vt_002c8640) f_0;
 u8 pad_4[0x5c];
 u8 f_60[0x2d];
 u8 f_8d;
 u8 pad_8e[2];
 s32 f_90;
};
struct R5uB5Holder_002c86b4 { GT_PTR32(R5uB5Obj_002c8640) f_0; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB5Vt_002c8640, f_20) == 0x20, "R5uB5Vt_002c8640.f_20");
_Static_assert(offsetof(R5uB5Obj_002c8640, f_60) == 0x60, "R5uB5Obj_002c8640.f_60");
_Static_assert(offsetof(R5uB5Obj_002c8640, f_8d) == 0x8d, "R5uB5Obj_002c8640.f_8d");
_Static_assert(offsetof(R5uB5Obj_002c8640, f_90) == 0x90, "R5uB5Obj_002c8640.f_90");
_Static_assert(sizeof(R5uB5Holder_002c86b4) == 4, "R5uB5Holder_002c86b4");
#endif

extern GT_PTR32(R5uB5Node_0057318c) r5u_ptr_0057318c;
extern GT_PTR32(R5uB5CbNode_004fb98c) r5u_ptr_004fb98c;
extern u8 r5u_data_004fb994[];
extern GT_PTR32(R5uB5CbNode_004fb9c0) r5u_ptr_004fb9c0;
extern u8 r5u_data_004fb9c8[];
extern void r5u_callee_003304e0(void *lock);
extern void r5u_callee_0033057c(void *lock);
extern s32 r5u_callee_00308880(R5uB5Arg_002bc290 *arg);
extern void r5u_callee_0030871c(R5uB5Arg_002bc290 *arg);
extern s32 r5u_callee_00311f40(u32 value, R5uB5Local_002bc32c *local);
extern s32 r5u_callee_00331fd8(u32 value1, u32 value2);
extern void r5u_callee_00330888(void *lock);
extern void r5u_callee_00330b2c(void *lock);
extern void r5u_callee_00330b24(void *lock);
extern s32 r5u_callee_002c8640(R5uB5Obj_002c8640 *object);

s32 r5u_b5_002bc290(u32 unused, R5uB5Arg_002bc290 *arg);
u32 r5u_b5_002bc32c(R5uB5Obj_002bc32c *object, u32 value, u32 value2, u32 value3);
s32 r5u_b5_002b8388(u32 value1, u32 value2);
u32 r5u_b5_002b8430(u32 value, u32 *out1, u32 *out2);
u32 r5u_b5_002b7e60(u8 *out, u32 value2, u32 value3, u32 value4);
void r5u_b5_002b5a9c(void);
void r5u_b5_002b5c48(void);
void r5u_b5_002bd654(R5uB5Arg_002bd654 *arg);
s32 r5u_b5_002c8640(R5uB5Obj_002c8640 *object);
s32 r5u_b5_002c86b4(R5uB5Holder_002c86b4 *holder);

#endif

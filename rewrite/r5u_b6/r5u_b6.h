/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 6 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B6_H
#define GT_R5U_B6_H
#include "../include/gt_types.h"

/* 0x002beeec: argument with object pointer, value and byte flag. */
typedef struct R5uB6Vt_002beeec R5uB6Vt_002beeec;
typedef struct R5uB6Obj_002beeec R5uB6Obj_002beeec;
typedef struct R5uB6Arg_002beeec R5uB6Arg_002beeec;
typedef void (*GtFn_R5uB6Vt_002beeec_f_34)(R5uB6Obj_002beeec *, u32, float, R5uB6Obj_002beeec *);
typedef void (*GtFn_R5uB6Vt_002beeec_f_38)(R5uB6Obj_002beeec *, u32);
struct R5uB6Vt_002beeec {
 u8 pad_0[0x34];
 GT_FNPTR32(GtFn_R5uB6Vt_002beeec_f_34) f_34;
 GT_FNPTR32(GtFn_R5uB6Vt_002beeec_f_38) f_38;
};
struct R5uB6Obj_002beeec { GT_PTR32(R5uB6Vt_002beeec) f_0; };
struct R5uB6Arg_002beeec { GT_PTR32(R5uB6Obj_002beeec) f_0; u32 f_4; u8 f_8; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6Vt_002beeec, f_34) == 0x34, "R5uB6Vt_002beeec.f_34");
_Static_assert(offsetof(R5uB6Vt_002beeec, f_38) == 0x38, "R5uB6Vt_002beeec.f_38");
_Static_assert(offsetof(R5uB6Arg_002beeec, f_4) == 4, "R5uB6Arg_002beeec.f_4");
_Static_assert(offsetof(R5uB6Arg_002beeec, f_8) == 8, "R5uB6Arg_002beeec.f_8");
#endif

/* 0x002bc448: control object with vtable, inner object at +8 and state at +0x54. */
typedef struct R5uB6Vt_002bc448 R5uB6Vt_002bc448;
typedef struct R5uB6Obj_002bc448 R5uB6Obj_002bc448;
typedef struct R5uB6VtObj_002bc448 R5uB6VtObj_002bc448;
typedef struct R5uB6State_002bc448 R5uB6State_002bc448;
typedef struct R5uB6Arg_002bc448 R5uB6Arg_002bc448;
typedef void (*GtFn_R5uB6Vt_002bc448_f_c)(R5uB6Arg_002bc448 *, u32, void *, void *);
struct R5uB6Vt_002bc448 {
 u8 pad_0[0xc];
 GT_FNPTR32(GtFn_R5uB6Vt_002bc448_f_c) f_c;
};
typedef void (*GtFn_R5uB6VtObj_002bc448_f_8)(R5uB6Obj_002bc448 *);
struct R5uB6VtObj_002bc448 {
 u8 pad_0[8];
 GT_FNPTR32(GtFn_R5uB6VtObj_002bc448_f_8) f_8;
};
struct R5uB6Obj_002bc448 {
 GT_PTR32(R5uB6VtObj_002bc448) f_0;
 u8 pad_4[0x50];
 GT_PTR32(R5uB6State_002bc448) f_54;
};
struct R5uB6State_002bc448 {
 u8 pad_0[0x28];
 u32 f_28;
 u32 f_2c;
 u8 f_30;
};
struct R5uB6Arg_002bc448 {
 GT_PTR32(R5uB6Vt_002bc448) f_0;
 u32 f_4;
 GT_PTR32(R5uB6Obj_002bc448) f_8;
 u8 f_c;
 u8 f_d;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6Vt_002bc448, f_c) == 0x0c, "R5uB6Vt_002bc448.f_c");
_Static_assert(offsetof(R5uB6VtObj_002bc448, f_8) == 0x08, "R5uB6VtObj_002bc448.f_8");
_Static_assert(offsetof(R5uB6Obj_002bc448, f_54) == 0x54, "R5uB6Obj_002bc448.f_54");
_Static_assert(offsetof(R5uB6Arg_002bc448, f_8) == 8, "R5uB6Arg_002bc448.f_8");
_Static_assert(offsetof(R5uB6Arg_002bc448, f_c) == 0x0c, "R5uB6Arg_002bc448.f_c");
_Static_assert(offsetof(R5uB6Arg_002bc448, f_d) == 0x0d, "R5uB6Arg_002bc448.f_d");
#endif

/* 0x002b1620: dispatch through source object slot 0x108 after two queries. */
typedef struct R5uB6VtArg_002b1620 R5uB6VtArg_002b1620;
typedef struct R5uB6Arg_002b1620 R5uB6Arg_002b1620;
typedef struct R5uB6VtObj_002b1620 R5uB6VtObj_002b1620;
typedef struct R5uB6Obj_002b1620 R5uB6Obj_002b1620;
typedef void (*GtFn_R5uB6VtArg_002b1620_f_108)(R5uB6Arg_002b1620 *, u32, u32);
struct R5uB6VtArg_002b1620 {
 u8 pad_0[0x108];
 GT_FNPTR32(GtFn_R5uB6VtArg_002b1620_f_108) f_108;
};
struct R5uB6Arg_002b1620 { GT_PTR32(R5uB6VtArg_002b1620) f_0; };
typedef u32 (*GtFn_R5uB6VtObj_002b1620_f_d8)(R5uB6Obj_002b1620 *);
typedef u32 (*GtFn_R5uB6VtObj_002b1620_f_dc)(R5uB6Obj_002b1620 *, u32, void *);
struct R5uB6VtObj_002b1620 {
 u8 pad_0[0xd8];
 GT_FNPTR32(GtFn_R5uB6VtObj_002b1620_f_d8) f_d8;
 GT_FNPTR32(GtFn_R5uB6VtObj_002b1620_f_dc) f_dc;
};
struct R5uB6Obj_002b1620 { GT_PTR32(R5uB6VtObj_002b1620) f_0; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6VtArg_002b1620, f_108) == 0x108, "R5uB6VtArg_002b1620.f_108");
_Static_assert(offsetof(R5uB6VtObj_002b1620, f_d8) == 0xd8, "R5uB6VtObj_002b1620.f_d8");
_Static_assert(offsetof(R5uB6VtObj_002b1620, f_dc) == 0xdc, "R5uB6VtObj_002b1620.f_dc");
#endif

/* 0x002cc2c8: object with lock at +4, byte +0x5d and result word +0x60. */
typedef struct R5uB6Vt_002cc2c8 R5uB6Vt_002cc2c8;
typedef struct R5uB6Obj_002cc2c8 R5uB6Obj_002cc2c8;
typedef void (*GtFn_R5uB6Vt_002cc2c8_f_0)(R5uB6Obj_002cc2c8 *, float);
typedef void (*GtFn_R5uB6Vt_002cc2c8_f_28)(R5uB6Obj_002cc2c8 *, float);
typedef void (*GtFn_R5uB6Vt_002cc2c8_f_44)(R5uB6Obj_002cc2c8 *);
typedef void (*GtFn_R5uB6Vt_002cc2c8_f_48)(R5uB6Obj_002cc2c8 *);
struct R5uB6Vt_002cc2c8 {
 GT_FNPTR32(GtFn_R5uB6Vt_002cc2c8_f_0) f_0;
 u8 pad_4[0x24];
 GT_FNPTR32(GtFn_R5uB6Vt_002cc2c8_f_28) f_28;
 u8 pad_2c[0x18];
 GT_FNPTR32(GtFn_R5uB6Vt_002cc2c8_f_44) f_44;
 GT_FNPTR32(GtFn_R5uB6Vt_002cc2c8_f_48) f_48;
};
struct R5uB6Obj_002cc2c8 {
 GT_PTR32(R5uB6Vt_002cc2c8) f_0;
 u8 f_lock[0x59];
 u8 f_5d;
 u8 pad_5e[2];
 s32 f_60;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6Vt_002cc2c8, f_0) == 0x00, "R5uB6Vt_002cc2c8.f_0");
_Static_assert(offsetof(R5uB6Vt_002cc2c8, f_28) == 0x28, "R5uB6Vt_002cc2c8.f_28");
_Static_assert(offsetof(R5uB6Vt_002cc2c8, f_44) == 0x44, "R5uB6Vt_002cc2c8.f_44");
_Static_assert(offsetof(R5uB6Vt_002cc2c8, f_48) == 0x48, "R5uB6Vt_002cc2c8.f_48");
_Static_assert(offsetof(R5uB6Obj_002cc2c8, f_5d) == 0x5d, "R5uB6Obj_002cc2c8.f_5d");
_Static_assert(offsetof(R5uB6Obj_002cc2c8, f_60) == 0x60, "R5uB6Obj_002cc2c8.f_60");
#endif

/* 0x002c7c78: holder -> inner object with lock +0xa8 and state bytes +0xa4/+0xa5. */
typedef struct R5uB6Vt_002c7c78 R5uB6Vt_002c7c78;
typedef struct R5uB6Inner_002c7c78 R5uB6Inner_002c7c78;
typedef struct R5uB6Holder_002c7c78 R5uB6Holder_002c7c78;
typedef void (*GtFn_R5uB6Vt_002c7c78_f_1c)(R5uB6Inner_002c7c78 *);
struct R5uB6Vt_002c7c78 {
 u8 pad_0[0x1c];
 GT_FNPTR32(GtFn_R5uB6Vt_002c7c78_f_1c) f_1c;
};
struct R5uB6Inner_002c7c78 {
 GT_PTR32(R5uB6Vt_002c7c78) f_0;
 u8 pad_4[0xa0];
 u8 f_a4;
 u8 f_a5;
 u8 pad_a6[2];
 u8 f_lock[0x10];
};
struct R5uB6Holder_002c7c78 { GT_PTR32(R5uB6Inner_002c7c78) f_0; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6Vt_002c7c78, f_1c) == 0x1c, "R5uB6Vt_002c7c78.f_1c");
_Static_assert(offsetof(R5uB6Inner_002c7c78, f_a4) == 0xa4, "R5uB6Inner_002c7c78.f_a4");
_Static_assert(offsetof(R5uB6Inner_002c7c78, f_a5) == 0xa5, "R5uB6Inner_002c7c78.f_a5");
_Static_assert(offsetof(R5uB6Inner_002c7c78, f_lock) == 0xa8, "R5uB6Inner_002c7c78.f_lock");
#endif

/* 0x002bf38c: callback slot +0x28, teardown slots +0x30/+0x34/+0x38. */
typedef struct R5uB6Vt_002bf38c R5uB6Vt_002bf38c;
typedef struct R5uB6Obj_002bf38c R5uB6Obj_002bf38c;
typedef struct R5uB6Param_002bf38c R5uB6Param_002bf38c;
typedef s32 (*GtFn_R5uB6Vt_002bf38c_f_28)(R5uB6Obj_002bf38c *, u32, u32, u32, float, float);
typedef void (*GtFn_R5uB6Vt_002bf38c_f_30)(R5uB6Obj_002bf38c *, u32, u32, float, float);
typedef void (*GtFn_R5uB6Vt_002bf38c_f_34)(R5uB6Obj_002bf38c *, u32, u32, float, float);
typedef void (*GtFn_R5uB6Vt_002bf38c_f_38)(R5uB6Obj_002bf38c *, u32);
struct R5uB6Vt_002bf38c {
 u8 pad_0[0x28];
 GT_FNPTR32(GtFn_R5uB6Vt_002bf38c_f_28) f_28;
 u8 pad_2c[4];
 GT_FNPTR32(GtFn_R5uB6Vt_002bf38c_f_30) f_30;
 GT_FNPTR32(GtFn_R5uB6Vt_002bf38c_f_34) f_34;
 GT_FNPTR32(GtFn_R5uB6Vt_002bf38c_f_38) f_38;
};
struct R5uB6Obj_002bf38c { GT_PTR32(R5uB6Vt_002bf38c) f_0; };
struct R5uB6Param_002bf38c { GT_PTR32(R5uB6Obj_002bf38c) f_0; u32 f_4; u8 f_8; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6Vt_002bf38c, f_28) == 0x28, "R5uB6Vt_002bf38c.f_28");
_Static_assert(offsetof(R5uB6Vt_002bf38c, f_30) == 0x30, "R5uB6Vt_002bf38c.f_30");
_Static_assert(offsetof(R5uB6Vt_002bf38c, f_34) == 0x34, "R5uB6Vt_002bf38c.f_34");
_Static_assert(offsetof(R5uB6Vt_002bf38c, f_38) == 0x38, "R5uB6Vt_002bf38c.f_38");
_Static_assert(offsetof(R5uB6Param_002bf38c, f_4) == 4, "R5uB6Param_002bf38c.f_4");
_Static_assert(offsetof(R5uB6Param_002bf38c, f_8) == 8, "R5uB6Param_002bf38c.f_8");
#endif

/* 0x002c5540: object -> parser state with format word at +0x30. */
typedef struct R5uB6Vt_002c5540 R5uB6Vt_002c5540;
typedef struct R5uB6State_002c5540 R5uB6State_002c5540;
typedef struct R5uB6In_002c5540 R5uB6In_002c5540;
typedef struct R5uB6Arg_002c5540 R5uB6Arg_002c5540;
typedef void (*GtFn_R5uB6Vt_002c5540_f_40)(R5uB6Arg_002c5540 *, R5uB6In_002c5540 *);
struct R5uB6Vt_002c5540 {
 u8 pad_0[0x40];
 GT_FNPTR32(GtFn_R5uB6Vt_002c5540_f_40) f_40;
};
struct R5uB6Arg_002c5540 { GT_PTR32(R5uB6Vt_002c5540) f_0; };
struct R5uB6In_002c5540 { u32 f_0; GT_PTR32(R5uB6State_002c5540) f_4; };
struct R5uB6State_002c5540 {
 u32 f_0;
 u8 pad_4[4];
 u32 f_8;
 u32 f_c;
 u8 pad_10[0x20];
 u32 f_30;
 u8 f_34;
 u8 f_35;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6Vt_002c5540, f_40) == 0x40, "R5uB6Vt_002c5540.f_40");
_Static_assert(offsetof(R5uB6In_002c5540, f_4) == 4, "R5uB6In_002c5540.f_4");
_Static_assert(offsetof(R5uB6State_002c5540, f_8) == 0x08, "R5uB6State_002c5540.f_8");
_Static_assert(offsetof(R5uB6State_002c5540, f_c) == 0x0c, "R5uB6State_002c5540.f_c");
_Static_assert(offsetof(R5uB6State_002c5540, f_30) == 0x30, "R5uB6State_002c5540.f_30");
_Static_assert(offsetof(R5uB6State_002c5540, f_34) == 0x34, "R5uB6State_002c5540.f_34");
_Static_assert(offsetof(R5uB6State_002c5540, f_35) == 0x35, "R5uB6State_002c5540.f_35");
#endif

/* 0x002bc4b4: create object, store parameters and dispatch. */
typedef struct R5uB6Vt_002bc4b4 R5uB6Vt_002bc4b4;
typedef struct R5uB6Obj_002bc4b4 R5uB6Obj_002bc4b4;
typedef struct R5uB6Ctrl_002bc4b4 R5uB6Ctrl_002bc4b4;
typedef struct R5uB6Arg_002bc4b4 R5uB6Arg_002bc4b4;
typedef void (*GtFn_R5uB6Vt_002bc4b4_f_8)(R5uB6Arg_002bc4b4 *, u32);
struct R5uB6Vt_002bc4b4 {
 u8 pad_0[8];
 GT_FNPTR32(GtFn_R5uB6Vt_002bc4b4_f_8) f_8;
};
struct R5uB6Ctrl_002bc4b4 { u8 pad_0[0x14]; u8 f_14; };
struct R5uB6Obj_002bc4b4 {
 GT_PTR32(R5uB6Vt_002bc4b4) f_0;
 u8 pad_4[0x50];
 GT_PTR32(R5uB6Ctrl_002bc4b4) f_54;
 u8 pad_58[0x10];
 u8 f_68;
 u8 pad_69[0x13];
 u32 f_7c;
};
struct R5uB6Arg_002bc4b4 {
 GT_PTR32(R5uB6Vt_002bc4b4) f_0;
 u32 f_4;
 GT_PTR32(R5uB6Obj_002bc4b4) f_8;
 u8 f_c;
 u8 f_d;
 u8 f_e;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6Vt_002bc4b4, f_8) == 0x08, "R5uB6Vt_002bc4b4.f_8");
_Static_assert(offsetof(R5uB6Ctrl_002bc4b4, f_14) == 0x14, "R5uB6Ctrl_002bc4b4.f_14");
_Static_assert(offsetof(R5uB6Obj_002bc4b4, f_54) == 0x54, "R5uB6Obj_002bc4b4.f_54");
_Static_assert(offsetof(R5uB6Obj_002bc4b4, f_68) == 0x68, "R5uB6Obj_002bc4b4.f_68");
_Static_assert(offsetof(R5uB6Obj_002bc4b4, f_7c) == 0x7c, "R5uB6Obj_002bc4b4.f_7c");
_Static_assert(offsetof(R5uB6Arg_002bc4b4, f_8) == 8, "R5uB6Arg_002bc4b4.f_8");
_Static_assert(offsetof(R5uB6Arg_002bc4b4, f_c) == 0x0c, "R5uB6Arg_002bc4b4.f_c");
_Static_assert(offsetof(R5uB6Arg_002bc4b4, f_d) == 0x0d, "R5uB6Arg_002bc4b4.f_d");
_Static_assert(offsetof(R5uB6Arg_002bc4b4, f_e) == 0x0e, "R5uB6Arg_002bc4b4.f_e");
#endif

/* 0x002c3edc: queue loop. */
typedef struct R5uB6Arg_002c3edc R5uB6Arg_002c3edc;
typedef void (*GtFn_R5uB6Arg_002c3edc_f_10)(u32);
struct R5uB6Arg_002c3edc {
 u8 pad_0[4];
 GT_PTR32(void) f_4;
 GT_PTR32(void) f_8;
 u8 f_c;
 u8 f_d;
 u8 pad_e[2];
 GT_FNPTR32(GtFn_R5uB6Arg_002c3edc_f_10) f_10;
 u32 f_14;
 u32 f_18;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6Arg_002c3edc, f_4) == 4, "R5uB6Arg_002c3edc.f_4");
_Static_assert(offsetof(R5uB6Arg_002c3edc, f_8) == 8, "R5uB6Arg_002c3edc.f_8");
_Static_assert(offsetof(R5uB6Arg_002c3edc, f_c) == 0x0c, "R5uB6Arg_002c3edc.f_c");
_Static_assert(offsetof(R5uB6Arg_002c3edc, f_d) == 0x0d, "R5uB6Arg_002c3edc.f_d");
_Static_assert(offsetof(R5uB6Arg_002c3edc, f_10) == 0x10, "R5uB6Arg_002c3edc.f_10");
_Static_assert(offsetof(R5uB6Arg_002c3edc, f_14) == 0x14, "R5uB6Arg_002c3edc.f_14");
_Static_assert(offsetof(R5uB6Arg_002c3edc, f_18) == 0x18, "R5uB6Arg_002c3edc.f_18");
#endif

/* 0x002b6264: merge 0x00573180 roster into sorted 0x004fba24 list, then sweep it. */
typedef struct R5uB6NodeA_00573180 R5uB6NodeA_00573180;
typedef struct R5uB6ObjA_00573180 R5uB6ObjA_00573180;
typedef struct R5uB6EntryB_004fba24 R5uB6EntryB_004fba24;
typedef struct R5uB6VtB_004fba24 R5uB6VtB_004fba24;
typedef struct R5uB6InnerB_004fba24 R5uB6InnerB_004fba24;
struct R5uB6NodeA_00573180 { GT_PTR32(R5uB6NodeA_00573180) f_0; GT_PTR32(R5uB6ObjA_00573180) f_4; };
struct R5uB6ObjA_00573180 {
 u8 pad_0[0xc];
 u32 f_c;
 u8 pad_10[8];
 u32 f_18;
};
typedef void (*GtFn_R5uB6VtB_004fba24_f_8)(R5uB6InnerB_004fba24 *);
struct R5uB6VtB_004fba24 {
 u8 pad_0[8];
 GT_FNPTR32(GtFn_R5uB6VtB_004fba24_f_8) f_8;
};
struct R5uB6InnerB_004fba24 {
 GT_PTR32(R5uB6VtB_004fba24) f_0;
 u8 pad_4[0x14];
 u32 f_18;
};
struct R5uB6EntryB_004fba24 {
 GT_PTR32(R5uB6InnerB_004fba24) f_0;
 u8 pad_4[4];
 GT_PTR32(R5uB6EntryB_004fba24) f_8;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB6NodeA_00573180, f_4) == 4, "R5uB6NodeA_00573180.f_4");
_Static_assert(offsetof(R5uB6ObjA_00573180, f_c) == 0x0c, "R5uB6ObjA_00573180.f_c");
_Static_assert(offsetof(R5uB6ObjA_00573180, f_18) == 0x18, "R5uB6ObjA_00573180.f_18");
_Static_assert(offsetof(R5uB6VtB_004fba24, f_8) == 0x08, "R5uB6VtB_004fba24.f_8");
_Static_assert(offsetof(R5uB6InnerB_004fba24, f_18) == 0x18, "R5uB6InnerB_004fba24.f_18");
_Static_assert(offsetof(R5uB6EntryB_004fba24, f_8) == 0x08, "R5uB6EntryB_004fba24.f_8");
#endif

extern void r5u_callee_00330888(void *lock);
extern void r5u_callee_00330b24(void *lock);
extern void r5u_callee_00330b2c(void *lock);
extern void r5u_callee_002c7c10(R5uB6Inner_002c7c78 *inner);
extern void r5u_callee_002c7788(R5uB6Inner_002c7c78 *inner, u32 value);
extern void r5u_callee_00257b7c(void *object);
extern u8 r5u_str_004afec4[];
extern R5uB6Obj_002bf38c *r5u_callee_002b5ef0(void *table);
extern u8 r5u_data_004b06f8[];
extern void r5u_callee_002b5cb0(void);
extern void r5u_callee_002d172c(R5uB6State_002c5540 *state, u32 zero, u32 size_class, u32 low, u32 mid);
extern void r5u_callee_002b5cfc(void);
extern R5uB6Obj_002bc4b4 *r5u_callee_0030aa48(u32 zero, u32 value);
extern void r5u_callee_0030c29c(R5uB6Obj_002bc4b4 *object);
extern void r5u_callee_00309e84(R5uB6Obj_002bc4b4 *object, u32 value);
extern void r5u_callee_0032a0b0(void);
extern void r5u_callee_00324c44(void *object);
extern void r5u_callee_0032a0ec(u32 value);
extern void r5u_callee_00324be8(void *object);
extern void r5u_callee_0031bc10(void *container, R5uB6EntryB_004fba24 *entry, void *value);
extern GT_PTR32(R5uB6NodeA_00573180) r5u_ptr_00573180;
extern u8 r5u_data_004fba20[];
extern GT_PTR32(R5uB6EntryB_004fba24) r5u_ptr_004fba24;

void r5u_b6_002beeec(R5uB6Arg_002beeec *param);
void r5u_b6_002bc448(R5uB6Arg_002bc448 *param, u32 value1, u32 value2, u32 value3);
void r5u_b6_002b1620(R5uB6Arg_002b1620 *param, GT_PTR32(R5uB6Obj_002b1620) *slot);
void r5u_b6_002cc2c8(R5uB6Obj_002cc2c8 *object, float fvalue);
u32 r5u_b6_002c7c78(R5uB6Holder_002c7c78 *holder, u32 value);
u32 r5u_b6_002bf38c(R5uB6Param_002bf38c *param, u32 value1, u32 value2, float f1, float f2);
void r5u_b6_002c5540(R5uB6Arg_002c5540 *param, R5uB6In_002c5540 *input);
u32 r5u_b6_002bc4b4(R5uB6Arg_002bc4b4 *param, u32 value1, u32 value2, u8 flag, u32 value3);
void r5u_b6_002c3edc(R5uB6Arg_002c3edc *param);
void r5u_b6_002b6264(void);

#endif

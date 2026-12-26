/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 1 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B1_H
#define GT_R5U_B1_H
#include "../include/gt_types.h"

/* 0x004fba28 list nodes (next at +4). */
typedef struct R5uB1Obj_004fba28 R5uB1Obj_004fba28;
typedef struct R5uB1Vt_004fba28 R5uB1Vt_004fba28;
typedef struct R5uB1Node_004fba28 R5uB1Node_004fba28;
typedef void (*GtFn_R5uB1Vt_004fba28_f_c)(void *);
typedef void (*GtFn_R5uB1Vt_004fba28_f_14)(void *);
struct R5uB1Vt_004fba28 {
    u8 pad_0[12];
    GT_FNPTR32(GtFn_R5uB1Vt_004fba28_f_c) f_c;
    u8 pad_10[4];
    GT_FNPTR32(GtFn_R5uB1Vt_004fba28_f_14) f_14;
};
struct R5uB1Obj_004fba28 {
    GT_PTR32(R5uB1Vt_004fba28) f_0;
};
struct R5uB1Node_004fba28 {
    GT_PTR32(R5uB1Obj_004fba28) f_0;
    GT_PTR32(R5uB1Node_004fba28) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB1Vt_004fba28, f_c) == 0x0c, "R5uB1Vt_004fba28.f_c");
_Static_assert(offsetof(R5uB1Vt_004fba28, f_14) == 0x14, "R5uB1Vt_004fba28.f_14");
_Static_assert(offsetof(R5uB1Obj_004fba28, f_0) == 0x00, "R5uB1Obj_004fba28.f_0");
_Static_assert(sizeof(R5uB1Obj_004fba28) == 4, "R5uB1Obj_004fba28");
_Static_assert(offsetof(R5uB1Node_004fba28, f_0) == 0x00, "R5uB1Node_004fba28.f_0");
_Static_assert(offsetof(R5uB1Node_004fba28, f_4) == 0x04, "R5uB1Node_004fba28.f_4");
_Static_assert(sizeof(R5uB1Node_004fba28) == 8, "R5uB1Node_004fba28");
#endif

/* 0x004fba18 list nodes (next at +4). */
typedef struct R5uB1Obj_004fba18 R5uB1Obj_004fba18;
typedef struct R5uB1Vt_004fba18 R5uB1Vt_004fba18;
typedef struct R5uB1Node_004fba18 R5uB1Node_004fba18;
typedef void (*GtFn_R5uB1Vt_004fba18_f_14)(void *);
struct R5uB1Vt_004fba18 {
    u8 pad_0[20];
    GT_FNPTR32(GtFn_R5uB1Vt_004fba18_f_14) f_14;
};
struct R5uB1Obj_004fba18 {
    GT_PTR32(R5uB1Vt_004fba18) f_0;
};
struct R5uB1Node_004fba18 {
    GT_PTR32(R5uB1Obj_004fba18) f_0;
    GT_PTR32(R5uB1Node_004fba18) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB1Vt_004fba18, f_14) == 0x14, "R5uB1Vt_004fba18.f_14");
_Static_assert(offsetof(R5uB1Obj_004fba18, f_0) == 0x00, "R5uB1Obj_004fba18.f_0");
_Static_assert(sizeof(R5uB1Obj_004fba18) == 4, "R5uB1Obj_004fba18");
_Static_assert(offsetof(R5uB1Node_004fba18, f_0) == 0x00, "R5uB1Node_004fba18.f_0");
_Static_assert(offsetof(R5uB1Node_004fba18, f_4) == 0x04, "R5uB1Node_004fba18.f_4");
_Static_assert(sizeof(R5uB1Node_004fba18) == 8, "R5uB1Node_004fba18");
#endif

/* 0x004fba24 list nodes (next at +8). */
typedef struct R5uB1Obj_004fba24 R5uB1Obj_004fba24;
typedef struct R5uB1Vt_004fba24 R5uB1Vt_004fba24;
typedef struct R5uB1Node_004fba24 R5uB1Node_004fba24;
typedef void (*GtFn_R5uB1Vt_004fba24_f_8)(void *);
typedef void (*GtFn_R5uB1Vt_004fba24_f_10)(void *);
struct R5uB1Vt_004fba24 {
    u8 pad_0[8];
    GT_FNPTR32(GtFn_R5uB1Vt_004fba24_f_8) f_8;
    u8 pad_c[4];
    GT_FNPTR32(GtFn_R5uB1Vt_004fba24_f_10) f_10;
};
struct R5uB1Obj_004fba24 {
    GT_PTR32(R5uB1Vt_004fba24) f_0;
};
struct R5uB1Node_004fba24 {
    GT_PTR32(R5uB1Obj_004fba24) f_0;
    u32 f_4;
    GT_PTR32(R5uB1Node_004fba24) f_8;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB1Vt_004fba24, f_8) == 0x08, "R5uB1Vt_004fba24.f_8");
_Static_assert(offsetof(R5uB1Vt_004fba24, f_10) == 0x10, "R5uB1Vt_004fba24.f_10");
_Static_assert(offsetof(R5uB1Obj_004fba24, f_0) == 0x00, "R5uB1Obj_004fba24.f_0");
_Static_assert(sizeof(R5uB1Obj_004fba24) == 4, "R5uB1Obj_004fba24");
_Static_assert(offsetof(R5uB1Node_004fba24, f_0) == 0x00, "R5uB1Node_004fba24.f_0");
_Static_assert(offsetof(R5uB1Node_004fba24, f_4) == 0x04, "R5uB1Node_004fba24.f_4");
_Static_assert(offsetof(R5uB1Node_004fba24, f_8) == 0x08, "R5uB1Node_004fba24.f_8");
_Static_assert(sizeof(R5uB1Node_004fba24) == 12, "R5uB1Node_004fba24");
#endif

/* 0x00573194 list nodes (object at +4, next at +0). */
typedef struct R5uB1Obj_00573194 R5uB1Obj_00573194;
typedef struct R5uB1Vt_00573194 R5uB1Vt_00573194;
typedef struct R5uB1Node_00573194 R5uB1Node_00573194;
typedef void (*GtFn_R5uB1Vt_00573194_f_c)(void *);
struct R5uB1Vt_00573194 {
    u8 pad_0[12];
    GT_FNPTR32(GtFn_R5uB1Vt_00573194_f_c) f_c;
};
struct R5uB1Obj_00573194 {
    GT_PTR32(R5uB1Vt_00573194) f_0;
};
struct R5uB1Node_00573194 {
    GT_PTR32(R5uB1Node_00573194) f_0;
    GT_PTR32(R5uB1Obj_00573194) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB1Vt_00573194, f_c) == 0x0c, "R5uB1Vt_00573194.f_c");
_Static_assert(offsetof(R5uB1Obj_00573194, f_0) == 0x00, "R5uB1Obj_00573194.f_0");
_Static_assert(sizeof(R5uB1Obj_00573194) == 4, "R5uB1Obj_00573194");
_Static_assert(offsetof(R5uB1Node_00573194, f_0) == 0x00, "R5uB1Node_00573194.f_0");
_Static_assert(offsetof(R5uB1Node_00573194, f_4) == 0x04, "R5uB1Node_00573194.f_4");
_Static_assert(sizeof(R5uB1Node_00573194) == 8, "R5uB1Node_00573194");
#endif

/* 0x0053c59c list nodes (next at +8). */
typedef struct R5uB1Obj_0053c59c R5uB1Obj_0053c59c;
typedef struct R5uB1Vt_0053c59c R5uB1Vt_0053c59c;
typedef struct R5uB1Node_0053c59c R5uB1Node_0053c59c;
typedef void (*GtFn_R5uB1Vt_0053c59c_f_14)(void *);
struct R5uB1Vt_0053c59c {
    u8 pad_0[20];
    GT_FNPTR32(GtFn_R5uB1Vt_0053c59c_f_14) f_14;
};
struct R5uB1Obj_0053c59c {
    GT_PTR32(R5uB1Vt_0053c59c) f_0;
};
struct R5uB1Node_0053c59c {
    GT_PTR32(R5uB1Obj_0053c59c) f_0;
    u32 f_4;
    GT_PTR32(R5uB1Node_0053c59c) f_8;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB1Vt_0053c59c, f_14) == 0x14, "R5uB1Vt_0053c59c.f_14");
_Static_assert(offsetof(R5uB1Obj_0053c59c, f_0) == 0x00, "R5uB1Obj_0053c59c.f_0");
_Static_assert(sizeof(R5uB1Obj_0053c59c) == 4, "R5uB1Obj_0053c59c");
_Static_assert(offsetof(R5uB1Node_0053c59c, f_0) == 0x00, "R5uB1Node_0053c59c.f_0");
_Static_assert(offsetof(R5uB1Node_0053c59c, f_4) == 0x04, "R5uB1Node_0053c59c.f_4");
_Static_assert(offsetof(R5uB1Node_0053c59c, f_8) == 0x08, "R5uB1Node_0053c59c.f_8");
_Static_assert(sizeof(R5uB1Node_0053c59c) == 12, "R5uB1Node_0053c59c");
#endif

/* 0x004fbca0 global object (slots 0x5c and 0x60). */
typedef struct R5uB1Obj_004fbca0 R5uB1Obj_004fbca0;
typedef struct R5uB1Vt_004fbca0 R5uB1Vt_004fbca0;
typedef void (*GtFn_R5uB1Vt_004fbca0_f_5c)(void *, u32);
typedef void (*GtFn_R5uB1Vt_004fbca0_f_60)(void *);
struct R5uB1Vt_004fbca0 {
    u8 pad_0[0x5c];
    GT_FNPTR32(GtFn_R5uB1Vt_004fbca0_f_5c) f_5c;
    GT_FNPTR32(GtFn_R5uB1Vt_004fbca0_f_60) f_60;
};
struct R5uB1Obj_004fbca0 {
    GT_PTR32(R5uB1Vt_004fbca0) f_0;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB1Vt_004fbca0, f_5c) == 0x5c, "R5uB1Vt_004fbca0.f_5c");
_Static_assert(offsetof(R5uB1Vt_004fbca0, f_60) == 0x60, "R5uB1Vt_004fbca0.f_60");
_Static_assert(offsetof(R5uB1Obj_004fbca0, f_0) == 0x00, "R5uB1Obj_004fbca0.f_0");
_Static_assert(sizeof(R5uB1Obj_004fbca0) == 4, "R5uB1Obj_004fbca0");
#endif

/* 0x002abdc4 / 0x002ad548 object with byte array at +0x14. */
typedef struct R5uB1Obj_002abdc4 R5uB1Obj_002abdc4;
typedef struct R5uB1Vt_002abdc4 R5uB1Vt_002abdc4;
typedef u32 (*GtFn_R5uB1Vt_002abdc4_f_d8)(void *);
struct R5uB1Vt_002abdc4 {
    u8 pad_0[0xd8];
    GT_FNPTR32(GtFn_R5uB1Vt_002abdc4_f_d8) f_d8;
};
struct R5uB1Obj_002abdc4 {
    GT_PTR32(R5uB1Vt_002abdc4) f_0;
    u8 pad_4[16];
    u8 f_14[];
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB1Vt_002abdc4, f_d8) == 0xd8, "R5uB1Vt_002abdc4.f_d8");
_Static_assert(offsetof(R5uB1Obj_002abdc4, f_0) == 0x00, "R5uB1Obj_002abdc4.f_0");
_Static_assert(offsetof(R5uB1Obj_002abdc4, f_14) == 0x14, "R5uB1Obj_002abdc4.f_14");
#endif

/* 0x002bef5c family context and object (slots 0x30, 0x34, 0x3c). */
typedef struct R5uB1Obj_002bef5c R5uB1Obj_002bef5c;
typedef struct R5uB1Vt_002bef5c R5uB1Vt_002bef5c;
typedef struct R5uB1Ctx_002bef5c R5uB1Ctx_002bef5c;
typedef void (*GtFn_R5uB1Vt_002bef5c_f_30)(void *, void *, u32);
typedef void (*GtFn_R5uB1Vt_002bef5c_f_34)(void *, void *, float);
typedef void (*GtFn_R5uB1Vt_002bef5c_f_3c)(void *, void *, float);
struct R5uB1Vt_002bef5c {
    u8 pad_0[0x30];
    GT_FNPTR32(GtFn_R5uB1Vt_002bef5c_f_30) f_30;
    GT_FNPTR32(GtFn_R5uB1Vt_002bef5c_f_34) f_34;
    u8 pad_38[4];
    GT_FNPTR32(GtFn_R5uB1Vt_002bef5c_f_3c) f_3c;
};
struct R5uB1Obj_002bef5c {
    GT_PTR32(R5uB1Vt_002bef5c) f_0;
};
struct R5uB1Ctx_002bef5c {
    GT_PTR32(R5uB1Obj_002bef5c) f_0;
    GT_PTR32(void) f_4;
    u8 f_8;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB1Vt_002bef5c, f_30) == 0x30, "R5uB1Vt_002bef5c.f_30");
_Static_assert(offsetof(R5uB1Vt_002bef5c, f_34) == 0x34, "R5uB1Vt_002bef5c.f_34");
_Static_assert(offsetof(R5uB1Vt_002bef5c, f_3c) == 0x3c, "R5uB1Vt_002bef5c.f_3c");
_Static_assert(offsetof(R5uB1Obj_002bef5c, f_0) == 0x00, "R5uB1Obj_002bef5c.f_0");
_Static_assert(sizeof(R5uB1Obj_002bef5c) == 4, "R5uB1Obj_002bef5c");
_Static_assert(offsetof(R5uB1Ctx_002bef5c, f_0) == 0x00, "R5uB1Ctx_002bef5c.f_0");
_Static_assert(offsetof(R5uB1Ctx_002bef5c, f_4) == 0x04, "R5uB1Ctx_002bef5c.f_4");
_Static_assert(offsetof(R5uB1Ctx_002bef5c, f_8) == 0x08, "R5uB1Ctx_002bef5c.f_8");
#endif

extern GT_PTR32(R5uB1Node_004fba28) r5u_ptr_004fba28;
extern GT_PTR32(R5uB1Node_004fba18) r5u_ptr_004fba18;
extern GT_PTR32(R5uB1Node_004fba24) r5u_ptr_004fba24;
extern GT_PTR32(R5uB1Node_00573194) r5u_ptr_00573194;
extern GT_PTR32(R5uB1Node_0053c59c) r5u_ptr_0053c59c;
extern u8 r5u_data_0053c5a4[];
extern GT_PTR32(R5uB1Obj_004fbca0) r5u_ptr_004fbca0;

extern void r5u_callee_002c3140(void *object);
extern u32 r5u_callee_00324dc4(void *object);
extern void r5u_callee_003304e0(void *object);
extern u32 r5u_callee_0033057c(void *object);
typedef void (*R5uB1Fn_00298778)(u32 value);
extern R5uB1Fn_00298778 r5u_callee_0029870c(void *object, u32 value2);
extern void r5u_callee_002b6314(void);

 u8 *r5u_b1_002abdc4(R5uB1Obj_002abdc4 *object, u32 index);
 u8 *r5u_b1_002ad548(R5uB1Obj_002abdc4 *object, u32 index);
void r5u_b1_002b5588(void);
void r5u_b1_002b5fc0(void);
void r5u_b1_002b611c(void);
void r5u_b1_002b6168(void);
void r5u_b1_002b61b4(void);
void r5u_b1_002b6314(void);
void r5u_b1_002b6360(void);
void r5u_b1_002b63ac(void);
void r5u_b1_002b9f48(void);
void r5u_b1_002bebac(u32 value);
void r5u_b1_002bec50(void);
void r5u_b1_002bef5c(R5uB1Ctx_002bef5c *ctx);
void r5u_b1_002bef90(R5uB1Ctx_002bef5c *ctx, float fvalue2);
void r5u_b1_002befb8(R5uB1Ctx_002bef5c *ctx, float fvalue2);
void r5u_b1_002c318c(void *object);
u32 r5u_b1_002c335c(void *object);
u32 r5u_b1_002c4d20(void);
u32 r5u_b1_00298778(void *object, u32 value2, u32 value3);

#endif

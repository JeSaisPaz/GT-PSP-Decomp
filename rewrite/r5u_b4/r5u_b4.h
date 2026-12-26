/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 4 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B4_H
#define GT_R5U_B4_H
#include "../include/gt_types.h"

/* 0x0057318c list (next at +0, object at +4). */
typedef struct R5uB4Vt_0057318c R5uB4Vt_0057318c;
typedef struct R5uB4Obj_0057318c R5uB4Obj_0057318c;
typedef struct R5uB4Node_0057318c R5uB4Node_0057318c;
typedef void (*GtFn_R5uB4Vt_0057318c_f_c)(void *);
typedef void (*GtFn_R5uB4Vt_0057318c_f_10)(void *);
typedef void (*GtFn_R5uB4Vt_0057318c_f_14)(void *);
typedef u32 (*GtFn_R5uB4Vt_0057318c_f_18)(void *, u32);
typedef u32 (*GtFn_R5uB4Vt_0057318c_f_24)(void *, u32, u32);
struct R5uB4Vt_0057318c {
    u8 pad_0[0x0c];
    GT_FNPTR32(GtFn_R5uB4Vt_0057318c_f_c) f_c;
    GT_FNPTR32(GtFn_R5uB4Vt_0057318c_f_10) f_10;
    GT_FNPTR32(GtFn_R5uB4Vt_0057318c_f_14) f_14;
    GT_FNPTR32(GtFn_R5uB4Vt_0057318c_f_18) f_18;
    u8 pad_1c[8];
    GT_FNPTR32(GtFn_R5uB4Vt_0057318c_f_24) f_24;
};
struct R5uB4Obj_0057318c {
    GT_PTR32(R5uB4Vt_0057318c) f_0;
};
struct R5uB4Node_0057318c {
    GT_PTR32(R5uB4Node_0057318c) f_0;
    GT_PTR32(R5uB4Obj_0057318c) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB4Vt_0057318c, f_c) == 0x0c, "R5uB4Vt_0057318c.f_c");
_Static_assert(offsetof(R5uB4Vt_0057318c, f_24) == 0x24, "R5uB4Vt_0057318c.f_24");
_Static_assert(offsetof(R5uB4Obj_0057318c, f_0) == 0x00, "R5uB4Obj_0057318c.f_0");
_Static_assert(sizeof(R5uB4Obj_0057318c) == 4, "R5uB4Obj_0057318c");
_Static_assert(offsetof(R5uB4Node_0057318c, f_0) == 0x00, "R5uB4Node_0057318c.f_0");
_Static_assert(offsetof(R5uB4Node_0057318c, f_4) == 0x04, "R5uB4Node_0057318c.f_4");
_Static_assert(sizeof(R5uB4Node_0057318c) == 8, "R5uB4Node_0057318c");
#endif

/* 0x00573190 list. */
typedef struct R5uB4Vt_00573190 R5uB4Vt_00573190;
typedef struct R5uB4Obj_00573190 R5uB4Obj_00573190;
typedef struct R5uB4Node_00573190 R5uB4Node_00573190;
typedef void (*GtFn_R5uB4Vt_00573190_f_8)(void *);
typedef void (*GtFn_R5uB4Vt_00573190_f_c)(void *);
typedef u32 (*GtFn_R5uB4Vt_00573190_f_10)(void *, u32, u32);
struct R5uB4Vt_00573190 {
    u8 pad_0[0x08];
    GT_FNPTR32(GtFn_R5uB4Vt_00573190_f_8) f_8;
    GT_FNPTR32(GtFn_R5uB4Vt_00573190_f_c) f_c;
    GT_FNPTR32(GtFn_R5uB4Vt_00573190_f_10) f_10;
};
struct R5uB4Obj_00573190 {
    GT_PTR32(R5uB4Vt_00573190) f_0;
};
struct R5uB4Node_00573190 {
    GT_PTR32(R5uB4Node_00573190) f_0;
    GT_PTR32(R5uB4Obj_00573190) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB4Vt_00573190, f_8) == 0x08, "R5uB4Vt_00573190.f_8");
_Static_assert(offsetof(R5uB4Vt_00573190, f_c) == 0x0c, "R5uB4Vt_00573190.f_c");
_Static_assert(offsetof(R5uB4Vt_00573190, f_10) == 0x10, "R5uB4Vt_00573190.f_10");
_Static_assert(offsetof(R5uB4Obj_00573190, f_0) == 0x00, "R5uB4Obj_00573190.f_0");
_Static_assert(sizeof(R5uB4Obj_00573190) == 4, "R5uB4Obj_00573190");
_Static_assert(offsetof(R5uB4Node_00573190, f_0) == 0x00, "R5uB4Node_00573190.f_0");
_Static_assert(offsetof(R5uB4Node_00573190, f_4) == 0x04, "R5uB4Node_00573190.f_4");
_Static_assert(sizeof(R5uB4Node_00573190) == 8, "R5uB4Node_00573190");
#endif

/* 0x00573184 list. */
typedef struct R5uB4Vt_00573184 R5uB4Vt_00573184;
typedef struct R5uB4Obj_00573184 R5uB4Obj_00573184;
typedef struct R5uB4Node_00573184 R5uB4Node_00573184;
typedef void (*GtFn_R5uB4Vt_00573184_f_64)(void *);
typedef void (*GtFn_R5uB4Vt_00573184_f_68)(void *);
typedef void (*GtFn_R5uB4Vt_00573184_f_6c)(void *);
struct R5uB4Vt_00573184 {
    u8 pad_0[0x64];
    GT_FNPTR32(GtFn_R5uB4Vt_00573184_f_64) f_64;
    GT_FNPTR32(GtFn_R5uB4Vt_00573184_f_68) f_68;
    GT_FNPTR32(GtFn_R5uB4Vt_00573184_f_6c) f_6c;
};
struct R5uB4Obj_00573184 {
    GT_PTR32(R5uB4Vt_00573184) f_0;
};
struct R5uB4Node_00573184 {
    GT_PTR32(R5uB4Node_00573184) f_0;
    GT_PTR32(R5uB4Obj_00573184) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB4Vt_00573184, f_64) == 0x64, "R5uB4Vt_00573184.f_64");
_Static_assert(offsetof(R5uB4Vt_00573184, f_68) == 0x68, "R5uB4Vt_00573184.f_68");
_Static_assert(offsetof(R5uB4Vt_00573184, f_6c) == 0x6c, "R5uB4Vt_00573184.f_6c");
_Static_assert(offsetof(R5uB4Obj_00573184, f_0) == 0x00, "R5uB4Obj_00573184.f_0");
_Static_assert(sizeof(R5uB4Obj_00573184) == 4, "R5uB4Obj_00573184");
_Static_assert(offsetof(R5uB4Node_00573184, f_0) == 0x00, "R5uB4Node_00573184.f_0");
_Static_assert(offsetof(R5uB4Node_00573184, f_4) == 0x04, "R5uB4Node_00573184.f_4");
_Static_assert(sizeof(R5uB4Node_00573184) == 8, "R5uB4Node_00573184");
#endif

/* 0x00573188 list. */
typedef struct R5uB4Vt_00573188 R5uB4Vt_00573188;
typedef struct R5uB4Obj_00573188 R5uB4Obj_00573188;
typedef struct R5uB4Node_00573188 R5uB4Node_00573188;
typedef void (*GtFn_R5uB4Vt_00573188_f_c)(void *);
typedef void (*GtFn_R5uB4Vt_00573188_f_10)(void *);
typedef void (*GtFn_R5uB4Vt_00573188_f_14)(void *);
typedef u32 (*GtFn_R5uB4Vt_00573188_f_20)(void *, u32);
struct R5uB4Vt_00573188 {
    u8 pad_0[0x0c];
    GT_FNPTR32(GtFn_R5uB4Vt_00573188_f_c) f_c;
    GT_FNPTR32(GtFn_R5uB4Vt_00573188_f_10) f_10;
    GT_FNPTR32(GtFn_R5uB4Vt_00573188_f_14) f_14;
    u8 pad_18[8];
    GT_FNPTR32(GtFn_R5uB4Vt_00573188_f_20) f_20;
};
struct R5uB4Obj_00573188 {
    GT_PTR32(R5uB4Vt_00573188) f_0;
};
struct R5uB4Node_00573188 {
    GT_PTR32(R5uB4Node_00573188) f_0;
    GT_PTR32(R5uB4Obj_00573188) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB4Vt_00573188, f_c) == 0x0c, "R5uB4Vt_00573188.f_c");
_Static_assert(offsetof(R5uB4Vt_00573188, f_10) == 0x10, "R5uB4Vt_00573188.f_10");
_Static_assert(offsetof(R5uB4Vt_00573188, f_14) == 0x14, "R5uB4Vt_00573188.f_14");
_Static_assert(offsetof(R5uB4Vt_00573188, f_20) == 0x20, "R5uB4Vt_00573188.f_20");
_Static_assert(offsetof(R5uB4Obj_00573188, f_0) == 0x00, "R5uB4Obj_00573188.f_0");
_Static_assert(sizeof(R5uB4Obj_00573188) == 4, "R5uB4Obj_00573188");
_Static_assert(offsetof(R5uB4Node_00573188, f_0) == 0x00, "R5uB4Node_00573188.f_0");
_Static_assert(offsetof(R5uB4Node_00573188, f_4) == 0x04, "R5uB4Node_00573188.f_4");
_Static_assert(sizeof(R5uB4Node_00573188) == 8, "R5uB4Node_00573188");
#endif

/* 0x002b9144: callback node with argument. */
typedef struct R5uB4Node_002b9144 R5uB4Node_002b9144;
typedef void (*GtFn_R5uB4Node_002b9144_f_0)(u32);
struct R5uB4Node_002b9144 {
    GT_FNPTR32(GtFn_R5uB4Node_002b9144_f_0) f_0;
    u32 f_4;
    GT_PTR32(R5uB4Node_002b9144) f_8;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB4Node_002b9144, f_0) == 0x00, "R5uB4Node_002b9144.f_0");
_Static_assert(offsetof(R5uB4Node_002b9144, f_4) == 0x04, "R5uB4Node_002b9144.f_4");
_Static_assert(offsetof(R5uB4Node_002b9144, f_8) == 0x08, "R5uB4Node_002b9144.f_8");
_Static_assert(sizeof(R5uB4Node_002b9144) == 12, "R5uB4Node_002b9144");
#endif

/* 0x002bbab8: dispatch slot by state byte. */
typedef struct R5uB4Vt_002bbab8 R5uB4Vt_002bbab8;
typedef struct R5uB4Obj_002bbab8 R5uB4Obj_002bbab8;
typedef void *(*GtFn_R5uB4Vt_002bbab8_f_0)(void *, void *, void *, void *, u32, u32, float);
typedef void *(*GtFn_R5uB4Vt_002bbab8_f_34)(void *, void *, void *, void *, void *, float, u32);
struct R5uB4Vt_002bbab8 {
    GT_FNPTR32(GtFn_R5uB4Vt_002bbab8_f_0) f_0;
    u8 pad_4[0x30];
    GT_FNPTR32(GtFn_R5uB4Vt_002bbab8_f_34) f_34;
};
struct R5uB4Obj_002bbab8 {
    GT_PTR32(R5uB4Vt_002bbab8) f_0;
    u8 pad_4[0x59];
    u8 f_5d;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB4Vt_002bbab8, f_0) == 0x00, "R5uB4Vt_002bbab8.f_0");
_Static_assert(offsetof(R5uB4Vt_002bbab8, f_34) == 0x34, "R5uB4Vt_002bbab8.f_34");
_Static_assert(offsetof(R5uB4Obj_002bbab8, f_0) == 0x00, "R5uB4Obj_002bbab8.f_0");
_Static_assert(offsetof(R5uB4Obj_002bbab8, f_5d) == 0x5d, "R5uB4Obj_002bbab8.f_5d");
#endif

extern GT_PTR32(R5uB4Node_00573184) r5u_ptr_00573184;
extern GT_PTR32(R5uB4Node_00573188) r5u_ptr_00573188;
extern GT_PTR32(R5uB4Node_0057318c) r5u_ptr_0057318c;
extern GT_PTR32(R5uB4Node_00573190) r5u_ptr_00573190;
extern u8 r5u_data_004fba94[];

extern void r5u_callee_002b5c28(void *data);
extern void r5u_callee_002b5c38(void *data);
extern void r5u_callee_002b6360(void);
extern void r5u_callee_002b63ac(void);
extern void r5u_callee_002b7298(void);
extern void r5u_callee_002b72e4(void);

void r5u_b4_002b7298(void);
void r5u_b4_002b72e4(void);
u32 r5u_b4_002b7924(u32 value);
void r5u_b4_002b7bb8(void);
void r5u_b4_002b7c10(void);
void r5u_b4_002b81d4(void);
void r5u_b4_002b8220(void);
void r5u_b4_002b826c(void);
u32 r5u_b4_002b82b8(u32 value);
u32 r5u_b4_002b8318(u32 value1, u32 value2);
void r5u_b4_002b8650(void);
void r5u_b4_002b869c(void);
void r5u_b4_002b86e8(void);
u32 r5u_b4_002b8844(u32 value1, u32 value2);
void r5u_b4_002b8ccc(void);
void r5u_b4_002b8d18(void);
void r5u_b4_002b8d8c(void);
void r5u_b4_002b8de0(void);
void r5u_b4_002b9144(R5uB4Node_002b9144 *node);
void *r5u_b4_002bbab8(R5uB4Obj_002bbab8 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7);

#endif

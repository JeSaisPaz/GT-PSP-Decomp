/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 2 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B2_H
#define GT_R5U_B2_H
#include "../include/gt_types.h"

typedef struct R5uB2Obj_0057317c R5uB2Obj_0057317c;
typedef struct R5uB2Vt_0057317c R5uB2Vt_0057317c;
typedef struct R5uB2Node_0057317c R5uB2Node_0057317c;
typedef void (*GtFn_R5uB2Vt_0057317c_f_18)(void *);
typedef void (*GtFn_R5uB2Vt_0057317c_f_1c)(void *);
typedef void (*GtFn_R5uB2Vt_0057317c_f_20)(void *, float);
typedef u32 (*GtFn_R5uB2Vt_0057317c_f_24)(void *);
typedef u32 (*GtFn_R5uB2Vt_0057317c_f_28)(void *);
typedef void (*GtFn_R5uB2Vt_0057317c_f_2c)(void *, u32);
typedef u32 (*GtFn_R5uB2Vt_0057317c_f_30)(void *, u32);
typedef void (*GtFn_R5uB2Vt_0057317c_f_34)(void *);
typedef u32 (*GtFn_R5uB2Vt_0057317c_f_38)(void *, u32, u32);
typedef void (*GtFn_R5uB2Vt_0057317c_f_3c)(void *, u32);
struct R5uB2Vt_0057317c {
    u8 pad_0[0x18];
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_18) f_18;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_1c) f_1c;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_20) f_20;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_24) f_24;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_28) f_28;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_2c) f_2c;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_30) f_30;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_34) f_34;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_38) f_38;
    GT_FNPTR32(GtFn_R5uB2Vt_0057317c_f_3c) f_3c;
};
struct R5uB2Obj_0057317c {
    GT_PTR32(R5uB2Vt_0057317c) f_0;
};
struct R5uB2Node_0057317c {
    GT_PTR32(R5uB2Node_0057317c) f_0;
    GT_PTR32(R5uB2Obj_0057317c) f_4;
};

typedef struct R5uB2Obj_00573184 R5uB2Obj_00573184;
typedef struct R5uB2Vt_00573184 R5uB2Vt_00573184;
typedef struct R5uB2Node_00573184 R5uB2Node_00573184;
typedef void (*GtFn_R5uB2Vt_00573184_f_64)(void *);
typedef void (*GtFn_R5uB2Vt_00573184_f_68)(void *);
typedef void (*GtFn_R5uB2Vt_00573184_f_6c)(void *);
struct R5uB2Vt_00573184 {
    u8 pad_0[0x64];
    GT_FNPTR32(GtFn_R5uB2Vt_00573184_f_64) f_64;
    GT_FNPTR32(GtFn_R5uB2Vt_00573184_f_68) f_68;
    GT_FNPTR32(GtFn_R5uB2Vt_00573184_f_6c) f_6c;
};
struct R5uB2Obj_00573184 {
    GT_PTR32(R5uB2Vt_00573184) f_0;
};
struct R5uB2Node_00573184 {
    GT_PTR32(R5uB2Node_00573184) f_0;
    GT_PTR32(R5uB2Obj_00573184) f_4;
};

typedef struct R5uB2Obj_00573188 R5uB2Obj_00573188;
typedef struct R5uB2Vt_00573188 R5uB2Vt_00573188;
typedef struct R5uB2Node_00573188 R5uB2Node_00573188;
typedef void (*GtFn_R5uB2Vt_00573188_f_c)(void *);
typedef void (*GtFn_R5uB2Vt_00573188_f_10)(void *);
typedef void (*GtFn_R5uB2Vt_00573188_f_14)(void *);
typedef void (*GtFn_R5uB2Vt_00573188_f_24)(void *, u32, u32);
struct R5uB2Vt_00573188 {
    u8 pad_0[0x0c];
    GT_FNPTR32(GtFn_R5uB2Vt_00573188_f_c) f_c;
    GT_FNPTR32(GtFn_R5uB2Vt_00573188_f_10) f_10;
    GT_FNPTR32(GtFn_R5uB2Vt_00573188_f_14) f_14;
    u8 pad_18[0x0c];
    GT_FNPTR32(GtFn_R5uB2Vt_00573188_f_24) f_24;
};
struct R5uB2Obj_00573188 {
    GT_PTR32(R5uB2Vt_00573188) f_0;
};
struct R5uB2Node_00573188 {
    GT_PTR32(R5uB2Node_00573188) f_0;
    GT_PTR32(R5uB2Obj_00573188) f_4;
};

#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB2Vt_0057317c, f_18) == 0x18, "R5uB2Vt_0057317c.f_18");
_Static_assert(offsetof(R5uB2Vt_0057317c, f_3c) == 0x3c, "R5uB2Vt_0057317c.f_3c");
_Static_assert(offsetof(R5uB2Obj_0057317c, f_0) == 0x00, "R5uB2Obj_0057317c.f_0");
_Static_assert(sizeof(R5uB2Obj_0057317c) == 4, "R5uB2Obj_0057317c");
_Static_assert(offsetof(R5uB2Node_0057317c, f_0) == 0x00, "R5uB2Node_0057317c.f_0");
_Static_assert(offsetof(R5uB2Node_0057317c, f_4) == 0x04, "R5uB2Node_0057317c.f_4");
_Static_assert(sizeof(R5uB2Node_0057317c) == 8, "R5uB2Node_0057317c");
_Static_assert(offsetof(R5uB2Vt_00573184, f_64) == 0x64, "R5uB2Vt_00573184.f_64");
_Static_assert(offsetof(R5uB2Vt_00573184, f_68) == 0x68, "R5uB2Vt_00573184.f_68");
_Static_assert(offsetof(R5uB2Vt_00573184, f_6c) == 0x6c, "R5uB2Vt_00573184.f_6c");
_Static_assert(offsetof(R5uB2Obj_00573184, f_0) == 0x00, "R5uB2Obj_00573184.f_0");
_Static_assert(sizeof(R5uB2Obj_00573184) == 4, "R5uB2Obj_00573184");
_Static_assert(offsetof(R5uB2Node_00573184, f_0) == 0x00, "R5uB2Node_00573184.f_0");
_Static_assert(offsetof(R5uB2Node_00573184, f_4) == 0x04, "R5uB2Node_00573184.f_4");
_Static_assert(sizeof(R5uB2Node_00573184) == 8, "R5uB2Node_00573184");
_Static_assert(offsetof(R5uB2Vt_00573188, f_c) == 0x0c, "R5uB2Vt_00573188.f_c");
_Static_assert(offsetof(R5uB2Vt_00573188, f_10) == 0x10, "R5uB2Vt_00573188.f_10");
_Static_assert(offsetof(R5uB2Vt_00573188, f_14) == 0x14, "R5uB2Vt_00573188.f_14");
_Static_assert(offsetof(R5uB2Vt_00573188, f_24) == 0x24, "R5uB2Vt_00573188.f_24");
_Static_assert(offsetof(R5uB2Obj_00573188, f_0) == 0x00, "R5uB2Obj_00573188.f_0");
_Static_assert(sizeof(R5uB2Obj_00573188) == 4, "R5uB2Obj_00573188");
_Static_assert(offsetof(R5uB2Node_00573188, f_0) == 0x00, "R5uB2Node_00573188.f_0");
_Static_assert(offsetof(R5uB2Node_00573188, f_4) == 0x04, "R5uB2Node_00573188.f_4");
_Static_assert(sizeof(R5uB2Node_00573188) == 8, "R5uB2Node_00573188");
#endif

/* 0x002b6c2c pair destroy + unregister. */
typedef struct R5uB2Obj_002b6c2c R5uB2Obj_002b6c2c;
typedef struct R5uB2Vt_002b6c2c R5uB2Vt_002b6c2c;
typedef struct R5uB2Holder_002b6c2c R5uB2Holder_002b6c2c;
typedef struct R5uB2Arg_002b6c2c R5uB2Arg_002b6c2c;
typedef void (*GtFn_R5uB2Vt_002b6c2c_f_34)(void *, void *, void *, void *, void *, float, float);
struct R5uB2Vt_002b6c2c {
    u8 pad_0[0x34];
    GT_FNPTR32(GtFn_R5uB2Vt_002b6c2c_f_34) f_34;
};
struct R5uB2Obj_002b6c2c {
    GT_PTR32(R5uB2Vt_002b6c2c) f_0;
};
struct R5uB2Holder_002b6c2c {
    GT_PTR32(R5uB2Obj_002b6c2c) f_0;
};
struct R5uB2Arg_002b6c2c {
    u8 pad_0[8];
    GT_PTR32(R5uB2Holder_002b6c2c) f_8;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB2Vt_002b6c2c, f_34) == 0x34, "R5uB2Vt_002b6c2c.f_34");
_Static_assert(offsetof(R5uB2Obj_002b6c2c, f_0) == 0x00, "R5uB2Obj_002b6c2c.f_0");
_Static_assert(sizeof(R5uB2Obj_002b6c2c) == 4, "R5uB2Obj_002b6c2c");
_Static_assert(offsetof(R5uB2Holder_002b6c2c, f_0) == 0x00, "R5uB2Holder_002b6c2c.f_0");
_Static_assert(sizeof(R5uB2Holder_002b6c2c) == 4, "R5uB2Holder_002b6c2c");
_Static_assert(offsetof(R5uB2Arg_002b6c2c, f_8) == 0x08, "R5uB2Arg_002b6c2c.f_8");
#endif

/* 0x002bef5c / 0x002befe0 context object with slot 0x40. */
typedef struct R5uB2Obj_002befe0 R5uB2Obj_002befe0;
typedef struct R5uB2Vt_002befe0 R5uB2Vt_002befe0;
typedef struct R5uB2Ctx_002befe0 R5uB2Ctx_002befe0;
typedef void (*GtFn_R5uB2Vt_002befe0_f_34)(void *, void *);
typedef void (*GtFn_R5uB2Vt_002befe0_f_38)(void *, void *);
typedef void (*GtFn_R5uB2Vt_002befe0_f_3c)(void *, void *);
typedef void (*GtFn_R5uB2Vt_002befe0_f_40)(void *, void *, u8 *, u32, u32, u32);
struct R5uB2Vt_002befe0 {
    u8 pad_0[0x34];
    GT_FNPTR32(GtFn_R5uB2Vt_002befe0_f_34) f_34;
    GT_FNPTR32(GtFn_R5uB2Vt_002befe0_f_38) f_38;
    GT_FNPTR32(GtFn_R5uB2Vt_002befe0_f_3c) f_3c;
    GT_FNPTR32(GtFn_R5uB2Vt_002befe0_f_40) f_40;
};
struct R5uB2Obj_002befe0 {
    GT_PTR32(R5uB2Vt_002befe0) f_0;
};
struct R5uB2Ctx_002befe0 {
    GT_PTR32(R5uB2Obj_002befe0) f_0;
    GT_PTR32(void) f_4;
    u8 f_8;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB2Vt_002befe0, f_34) == 0x34, "R5uB2Vt_002befe0.f_34");
_Static_assert(offsetof(R5uB2Vt_002befe0, f_40) == 0x40, "R5uB2Vt_002befe0.f_40");
_Static_assert(offsetof(R5uB2Obj_002befe0, f_0) == 0x00, "R5uB2Obj_002befe0.f_0");
_Static_assert(sizeof(R5uB2Obj_002befe0) == 4, "R5uB2Obj_002befe0");
_Static_assert(offsetof(R5uB2Ctx_002befe0, f_0) == 0x00, "R5uB2Ctx_002befe0.f_0");
_Static_assert(offsetof(R5uB2Ctx_002befe0, f_4) == 0x04, "R5uB2Ctx_002befe0.f_4");
_Static_assert(offsetof(R5uB2Ctx_002befe0, f_8) == 0x08, "R5uB2Ctx_002befe0.f_8");
#endif

extern GT_PTR32(R5uB2Node_0057317c) r5u_ptr_0057317c;
extern GT_PTR32(R5uB2Node_00573184) r5u_ptr_00573184;
extern GT_PTR32(R5uB2Node_00573188) r5u_ptr_00573188;

extern void r5u_callee_002b6b9c(void *manager, R5uB2Arg_002b6c2c *arg);

void r5u_b2_002b5740(void);
void r5u_b2_002b578c(float fvalue);
u32 r5u_b2_002b57e0(void);
u32 r5u_b2_002b583c(void);
void r5u_b2_002b5894(u32 value);
u32 r5u_b2_002b58e8(u32 value);
void r5u_b2_002b594c(void);
u32 r5u_b2_002b5998(u32 value1, u32 value2);
void r5u_b2_002b5a08(u32 value);
void r5u_b2_002b5cb0(void);
void r5u_b2_002b5cfc(void);
void r5u_b2_002b6c2c(void *manager, R5uB2Arg_002b6c2c *arg, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7);
void r5u_b2_002b716c(void);
void r5u_b2_002b71b8(void);
void r5u_b2_002b7204(void);
void r5u_b2_002b7504(void);
void r5u_b2_002b788c(void);
void r5u_b2_002b78d8(void);
void r5u_b2_002b7984(u32 value1, u32 value2);
u32 r5u_b2_002befe0(R5uB2Ctx_002befe0 *ctx);

#endif

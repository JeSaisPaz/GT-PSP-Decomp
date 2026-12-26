/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 3 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B3_H
#define GT_R5U_B3_H
#include "../include/gt_types.h"

/* 0x00297e40 / 0x00298014: locked nested table lookup. */
typedef struct R5uB3Vt_00297e40 R5uB3Vt_00297e40;
typedef struct R5uB3Obj_00297e40 R5uB3Obj_00297e40;
typedef struct R5uB3Inner_00297e40 R5uB3Inner_00297e40;
typedef struct R5uB3Base_00297e40 R5uB3Base_00297e40;
typedef void (*GtFn_R5uB3Vt_00297e40_f_c)(void *, void *);
struct R5uB3Vt_00297e40 {
    u8 pad_0[0x0c];
    GT_FNPTR32(GtFn_R5uB3Vt_00297e40_f_c) f_c;
};
struct R5uB3Obj_00297e40 {
    GT_PTR32(R5uB3Vt_00297e40) f_0;
};
struct R5uB3Inner_00297e40 {
    u8 pad_0[0x14];
    GT_PTR32(R5uB3Obj_00297e40) f_14[];
};
struct R5uB3Base_00297e40 {
    u8 pad_0[0x4c];
    u8 f_4c[0x2c];
    GT_PTR32(R5uB3Inner_00297e40) f_78;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_00297e40, f_c) == 0x0c, "R5uB3Vt_00297e40.f_c");
_Static_assert(offsetof(R5uB3Obj_00297e40, f_0) == 0x00, "R5uB3Obj_00297e40.f_0");
_Static_assert(sizeof(R5uB3Obj_00297e40) == 4, "R5uB3Obj_00297e40");
_Static_assert(offsetof(R5uB3Inner_00297e40, f_14) == 0x14, "R5uB3Inner_00297e40.f_14");
_Static_assert(offsetof(R5uB3Base_00297e40, f_4c) == 0x4c, "R5uB3Base_00297e40.f_4c");
_Static_assert(offsetof(R5uB3Base_00297e40, f_78) == 0x78, "R5uB3Base_00297e40.f_78");
#endif

typedef struct R5uB3Vt_00298014 R5uB3Vt_00298014;
typedef struct R5uB3Obj_00298014 R5uB3Obj_00298014;
typedef struct R5uB3Inner_00298014 R5uB3Inner_00298014;
typedef struct R5uB3Base_00298014 R5uB3Base_00298014;
typedef void (*GtFn_R5uB3Vt_00298014_f_c)(void *, void *);
struct R5uB3Vt_00298014 {
    u8 pad_0[0x0c];
    GT_FNPTR32(GtFn_R5uB3Vt_00298014_f_c) f_c;
};
struct R5uB3Obj_00298014 {
    GT_PTR32(R5uB3Vt_00298014) f_0;
};
struct R5uB3Inner_00298014 {
    u8 pad_0[0x14];
    GT_PTR32(R5uB3Obj_00298014) f_14[];
};
struct R5uB3Base_00298014 {
    u8 pad_0[0x4c];
    u8 f_4c[0x28];
    GT_PTR32(R5uB3Inner_00298014) f_74;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_00298014, f_c) == 0x0c, "R5uB3Vt_00298014.f_c");
_Static_assert(offsetof(R5uB3Obj_00298014, f_0) == 0x00, "R5uB3Obj_00298014.f_0");
_Static_assert(sizeof(R5uB3Obj_00298014) == 4, "R5uB3Obj_00298014");
_Static_assert(offsetof(R5uB3Inner_00298014, f_14) == 0x14, "R5uB3Inner_00298014.f_14");
_Static_assert(offsetof(R5uB3Base_00298014, f_4c) == 0x4c, "R5uB3Base_00298014.f_4c");
_Static_assert(offsetof(R5uB3Base_00298014, f_74) == 0x74, "R5uB3Base_00298014.f_74");
#endif

/* 0x0029da28: stream big-endian u16 into frame bytes. */
typedef struct R5uB3Vt_0029da28 R5uB3Vt_0029da28;
typedef struct R5uB3Obj_0029da28 R5uB3Obj_0029da28;
typedef struct R5uB3Frame_0029da28 R5uB3Frame_0029da28;
typedef void (*GtFn_R5uB3Vt_0029da28_f_110)(void *, u8 *, u32);
struct R5uB3Vt_0029da28 {
    u8 pad_0[0x110];
    GT_FNPTR32(GtFn_R5uB3Vt_0029da28_f_110) f_110;
};
struct R5uB3Obj_0029da28 {
    GT_PTR32(R5uB3Vt_0029da28) f_0;
};
struct R5uB3Frame_0029da28 {
    u8 f_20[2];
    u8 f_1e[14];
};
_Static_assert(offsetof(R5uB3Frame_0029da28, f_20) == 0x0, "R5uB3Frame_0029da28.f_20");
_Static_assert(offsetof(R5uB3Frame_0029da28, f_1e) == 0x2, "R5uB3Frame_0029da28.f_1e");
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_0029da28, f_110) == 0x110, "R5uB3Vt_0029da28.f_110");
_Static_assert(offsetof(R5uB3Obj_0029da28, f_0) == 0x00, "R5uB3Obj_0029da28.f_0");
_Static_assert(sizeof(R5uB3Obj_0029da28) == 4, "R5uB3Obj_0029da28");
#endif

/* 0x0029f040: callback node list. */
typedef struct R5uB3Node_0029f040 R5uB3Node_0029f040;
typedef void (*GtFn_R5uB3Node_0029f040_f_0)(u32);
struct R5uB3Node_0029f040 {
    GT_FNPTR32(GtFn_R5uB3Node_0029f040_f_0) f_0;
    GT_PTR32(R5uB3Node_0029f040) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Node_0029f040, f_0) == 0x00, "R5uB3Node_0029f040.f_0");
_Static_assert(offsetof(R5uB3Node_0029f040, f_4) == 0x04, "R5uB3Node_0029f040.f_4");
_Static_assert(sizeof(R5uB3Node_0029f040) == 8, "R5uB3Node_0029f040");
#endif

/* 0x002a7da4 / 0x002a826c / 0x002a8738: stream data setters. */
typedef struct R5uB3Vt_002a7da4 R5uB3Vt_002a7da4;
typedef struct R5uB3Obj_002a7da4 R5uB3Obj_002a7da4;
typedef struct R5uB3Src_002a7da4 R5uB3Src_002a7da4;
typedef struct R5uB3Data_002a7da4 R5uB3Data_002a7da4;
typedef u16 (*GtFn_R5uB3Vt_002a7da4_f_48)(void *);
struct R5uB3Vt_002a7da4 {
    u8 pad_0[0x48];
    GT_FNPTR32(GtFn_R5uB3Vt_002a7da4_f_48) f_48;
};
struct R5uB3Obj_002a7da4 {
    GT_PTR32(R5uB3Vt_002a7da4) f_0;
};
struct R5uB3Src_002a7da4 {
    u8 pad_0[0x0c];
    GT_PTR32(u16) f_c;
};
struct R5uB3Data_002a7da4 {
    u8 pad_0[0x18];
    GT_PTR32(R5uB3Src_002a7da4) f_18;
    GT_PTR32(u16) f_1c;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_002a7da4, f_48) == 0x48, "R5uB3Vt_002a7da4.f_48");
_Static_assert(offsetof(R5uB3Obj_002a7da4, f_0) == 0x00, "R5uB3Obj_002a7da4.f_0");
_Static_assert(sizeof(R5uB3Obj_002a7da4) == 4, "R5uB3Obj_002a7da4");
_Static_assert(offsetof(R5uB3Src_002a7da4, f_c) == 0x0c, "R5uB3Src_002a7da4.f_c");
_Static_assert(offsetof(R5uB3Data_002a7da4, f_18) == 0x18, "R5uB3Data_002a7da4.f_18");
_Static_assert(offsetof(R5uB3Data_002a7da4, f_1c) == 0x1c, "R5uB3Data_002a7da4.f_1c");
#endif

typedef struct R5uB3Vt_002a826c R5uB3Vt_002a826c;
typedef struct R5uB3Obj_002a826c R5uB3Obj_002a826c;
typedef struct R5uB3Src_002a826c R5uB3Src_002a826c;
typedef struct R5uB3Data_002a826c R5uB3Data_002a826c;
typedef u8 (*GtFn_R5uB3Vt_002a826c_f_44)(void *);
struct R5uB3Vt_002a826c {
    u8 pad_0[0x44];
    GT_FNPTR32(GtFn_R5uB3Vt_002a826c_f_44) f_44;
};
struct R5uB3Obj_002a826c {
    GT_PTR32(R5uB3Vt_002a826c) f_0;
};
struct R5uB3Src_002a826c {
    u8 pad_0[0x0c];
    GT_PTR32(u8) f_c;
};
struct R5uB3Data_002a826c {
    u8 pad_0[0x18];
    GT_PTR32(R5uB3Src_002a826c) f_18;
    GT_PTR32(u8) f_1c;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_002a826c, f_44) == 0x44, "R5uB3Vt_002a826c.f_44");
_Static_assert(offsetof(R5uB3Obj_002a826c, f_0) == 0x00, "R5uB3Obj_002a826c.f_0");
_Static_assert(sizeof(R5uB3Obj_002a826c) == 4, "R5uB3Obj_002a826c");
_Static_assert(offsetof(R5uB3Src_002a826c, f_c) == 0x0c, "R5uB3Src_002a826c.f_c");
_Static_assert(offsetof(R5uB3Data_002a826c, f_18) == 0x18, "R5uB3Data_002a826c.f_18");
_Static_assert(offsetof(R5uB3Data_002a826c, f_1c) == 0x1c, "R5uB3Data_002a826c.f_1c");
#endif

typedef struct R5uB3Vt_002a8738 R5uB3Vt_002a8738;
typedef struct R5uB3Obj_002a8738 R5uB3Obj_002a8738;
typedef struct R5uB3Src_002a8738 R5uB3Src_002a8738;
typedef struct R5uB3Data_002a8738 R5uB3Data_002a8738;
typedef u8 (*GtFn_R5uB3Vt_002a8738_f_30)(void *);
struct R5uB3Vt_002a8738 {
    u8 pad_0[0x30];
    GT_FNPTR32(GtFn_R5uB3Vt_002a8738_f_30) f_30;
};
struct R5uB3Obj_002a8738 {
    GT_PTR32(R5uB3Vt_002a8738) f_0;
};
struct R5uB3Src_002a8738 {
    u8 pad_0[0x0c];
    GT_PTR32(u8) f_c;
};
struct R5uB3Data_002a8738 {
    u8 pad_0[0x18];
    GT_PTR32(R5uB3Src_002a8738) f_18;
    GT_PTR32(u8) f_1c;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_002a8738, f_30) == 0x30, "R5uB3Vt_002a8738.f_30");
_Static_assert(offsetof(R5uB3Obj_002a8738, f_0) == 0x00, "R5uB3Obj_002a8738.f_0");
_Static_assert(sizeof(R5uB3Obj_002a8738) == 4, "R5uB3Obj_002a8738");
_Static_assert(offsetof(R5uB3Src_002a8738, f_c) == 0x0c, "R5uB3Src_002a8738.f_c");
_Static_assert(offsetof(R5uB3Data_002a8738, f_18) == 0x18, "R5uB3Data_002a8738.f_18");
_Static_assert(offsetof(R5uB3Data_002a8738, f_1c) == 0x1c, "R5uB3Data_002a8738.f_1c");
#endif

/* 0x002abe14 / 0x002ad598: byte-array owner. */
typedef struct R5uB3Vt_002abe14 R5uB3Vt_002abe14;
typedef struct R5uB3Obj_002abe14 R5uB3Obj_002abe14;
typedef u32 (*GtFn_R5uB3Vt_002abe14_f_d8)(void *);
struct R5uB3Vt_002abe14 {
    u8 pad_0[0xd8];
    GT_FNPTR32(GtFn_R5uB3Vt_002abe14_f_d8) f_d8;
};
struct R5uB3Obj_002abe14 {
    GT_PTR32(R5uB3Vt_002abe14) f_0;
    u8 pad_4[16];
    u8 f_14[];
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_002abe14, f_d8) == 0xd8, "R5uB3Vt_002abe14.f_d8");
_Static_assert(offsetof(R5uB3Obj_002abe14, f_0) == 0x00, "R5uB3Obj_002abe14.f_0");
_Static_assert(offsetof(R5uB3Obj_002abe14, f_14) == 0x14, "R5uB3Obj_002abe14.f_14");
#endif

typedef struct R5uB3Vt_002ad598 R5uB3Vt_002ad598;
typedef struct R5uB3Obj_002ad598 R5uB3Obj_002ad598;
typedef u32 (*GtFn_R5uB3Vt_002ad598_f_d8)(void *);
struct R5uB3Vt_002ad598 {
    u8 pad_0[0xd8];
    GT_FNPTR32(GtFn_R5uB3Vt_002ad598_f_d8) f_d8;
};
struct R5uB3Obj_002ad598 {
    GT_PTR32(R5uB3Vt_002ad598) f_0;
    u8 pad_4[16];
    u8 f_14[];
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_002ad598, f_d8) == 0xd8, "R5uB3Vt_002ad598.f_d8");
_Static_assert(offsetof(R5uB3Obj_002ad598, f_0) == 0x00, "R5uB3Obj_002ad598.f_0");
_Static_assert(offsetof(R5uB3Obj_002ad598, f_14) == 0x14, "R5uB3Obj_002ad598.f_14");
#endif

/* 0x002b6964 / 0x002b69ac / 0x002b69d8: holder dispatch. */
typedef struct R5uB3Vt_002b6964 R5uB3Vt_002b6964;
typedef struct R5uB3Obj_002b6964 R5uB3Obj_002b6964;
typedef struct R5uB3Holder_002b6964 R5uB3Holder_002b6964;
typedef struct R5uB3Arg_002b6964 R5uB3Arg_002b6964;
typedef void (*GtFn_R5uB3Vt_002b6964_f_30)(void *, void *, u32, void *, void *, void *, float, float, float, float);
typedef void (*GtFn_R5uB3Vt_002b6964_f_3c)(void *, void *, void *, u32, u32, u32, float, float, float, float);
typedef void (*GtFn_R5uB3Vt_002b6964_f_40)(void *, void *, void *, void *, void *, u32, float, float, float, float);
struct R5uB3Vt_002b6964 {
    u8 pad_0[0x30];
    GT_FNPTR32(GtFn_R5uB3Vt_002b6964_f_30) f_30;
    u8 pad_34[8];
    GT_FNPTR32(GtFn_R5uB3Vt_002b6964_f_3c) f_3c;
    GT_FNPTR32(GtFn_R5uB3Vt_002b6964_f_40) f_40;
};
struct R5uB3Obj_002b6964 {
    GT_PTR32(R5uB3Vt_002b6964) f_0;
};
struct R5uB3Holder_002b6964 {
    GT_PTR32(R5uB3Obj_002b6964) f_0;
};
struct R5uB3Arg_002b6964 {
    u8 pad_0[8];
    GT_PTR32(R5uB3Holder_002b6964) f_8;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_002b6964, f_30) == 0x30, "R5uB3Vt_002b6964.f_30");
_Static_assert(offsetof(R5uB3Vt_002b6964, f_3c) == 0x3c, "R5uB3Vt_002b6964.f_3c");
_Static_assert(offsetof(R5uB3Vt_002b6964, f_40) == 0x40, "R5uB3Vt_002b6964.f_40");
_Static_assert(offsetof(R5uB3Obj_002b6964, f_0) == 0x00, "R5uB3Obj_002b6964.f_0");
_Static_assert(sizeof(R5uB3Obj_002b6964) == 4, "R5uB3Obj_002b6964");
_Static_assert(offsetof(R5uB3Holder_002b6964, f_0) == 0x00, "R5uB3Holder_002b6964.f_0");
_Static_assert(sizeof(R5uB3Holder_002b6964) == 4, "R5uB3Holder_002b6964");
_Static_assert(offsetof(R5uB3Arg_002b6964, f_8) == 0x08, "R5uB3Arg_002b6964.f_8");
#endif

/* 0x002b7550/0x002b7ae0/0x002b7b20/0x002b7b60: slot indirection. */
typedef struct R5uB3VirtualVt R5uB3VirtualVt;
typedef struct R5uB3VirtualObj R5uB3VirtualObj;
typedef struct R5uB3VirtualSlot R5uB3VirtualSlot;
typedef u32 (*GtFn_R5uB3VirtualVt_f_18)(void *, void *, void *);
typedef u32 (*GtFn_R5uB3VirtualVt_f_1c)(void *, void *);
typedef u8 *(*GtFn_R5uB3VirtualVt_f_30)(void *);
typedef u32 (*GtFn_R5uB3VirtualVt_f_34)(void *);
struct R5uB3VirtualVt {
    u8 pad_0[0x18];
    GT_FNPTR32(GtFn_R5uB3VirtualVt_f_18) f_18;
    GT_FNPTR32(GtFn_R5uB3VirtualVt_f_1c) f_1c;
    u8 pad_20[0x10];
    GT_FNPTR32(GtFn_R5uB3VirtualVt_f_30) f_30;
    GT_FNPTR32(GtFn_R5uB3VirtualVt_f_34) f_34;
};
struct R5uB3VirtualObj {
    GT_PTR32(R5uB3VirtualVt) f_0;
};
struct R5uB3VirtualSlot {
    GT_PTR32(R5uB3VirtualObj) f_0;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3VirtualVt, f_18) == 0x18, "R5uB3VirtualVt.f_18");
_Static_assert(offsetof(R5uB3VirtualVt, f_30) == 0x30, "R5uB3VirtualVt.f_30");
_Static_assert(offsetof(R5uB3VirtualVt, f_34) == 0x34, "R5uB3VirtualVt.f_34");
_Static_assert(offsetof(R5uB3VirtualObj, f_0) == 0x00, "R5uB3VirtualObj.f_0");
_Static_assert(sizeof(R5uB3VirtualObj) == 4, "R5uB3VirtualObj");
_Static_assert(offsetof(R5uB3VirtualSlot, f_0) == 0x00, "R5uB3VirtualSlot.f_0");
_Static_assert(sizeof(R5uB3VirtualSlot) == 4, "R5uB3VirtualSlot");
#endif

/* 0x002b7c64: 0x00573188 list wrapper. */
typedef struct R5uB3Vt_00573188 R5uB3Vt_00573188;
typedef struct R5uB3Obj_00573188 R5uB3Obj_00573188;
typedef struct R5uB3Node_00573188 R5uB3Node_00573188;
typedef void (*GtFn_R5uB3Vt_00573188_f_14)(void *);
struct R5uB3Vt_00573188 {
    u8 pad_0[0x14];
    GT_FNPTR32(GtFn_R5uB3Vt_00573188_f_14) f_14;
};
struct R5uB3Obj_00573188 {
    GT_PTR32(R5uB3Vt_00573188) f_0;
};
struct R5uB3Node_00573188 {
    GT_PTR32(R5uB3Node_00573188) f_0;
    GT_PTR32(R5uB3Obj_00573188) f_4;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_00573188, f_14) == 0x14, "R5uB3Vt_00573188.f_14");
_Static_assert(offsetof(R5uB3Obj_00573188, f_0) == 0x00, "R5uB3Obj_00573188.f_0");
_Static_assert(sizeof(R5uB3Obj_00573188) == 4, "R5uB3Obj_00573188");
_Static_assert(offsetof(R5uB3Node_00573188, f_0) == 0x00, "R5uB3Node_00573188.f_0");
_Static_assert(offsetof(R5uB3Node_00573188, f_4) == 0x04, "R5uB3Node_00573188.f_4");
_Static_assert(sizeof(R5uB3Node_00573188) == 8, "R5uB3Node_00573188");
#endif

/* 0x002bc030: lazy-init guarded workarea. */
typedef struct R5uB3Vt_002bc030 R5uB3Vt_002bc030;
typedef struct R5uB3Obj_002bc030 R5uB3Obj_002bc030;
typedef void (*GtFn_R5uB3Vt_002bc030_f_4)(void *);
struct R5uB3Vt_002bc030 {
    u8 pad_0[4];
    GT_FNPTR32(GtFn_R5uB3Vt_002bc030_f_4) f_4;
};
struct R5uB3Obj_002bc030 {
    GT_PTR32(R5uB3Vt_002bc030) f_0;
    u8 f_4[0x58];
    u8 f_5c;
    u8 f_5d;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_002bc030, f_4) == 0x04, "R5uB3Vt_002bc030.f_4");
_Static_assert(offsetof(R5uB3Obj_002bc030, f_0) == 0x00, "R5uB3Obj_002bc030.f_0");
_Static_assert(offsetof(R5uB3Obj_002bc030, f_4) == 0x04, "R5uB3Obj_002bc030.f_4");
_Static_assert(offsetof(R5uB3Obj_002bc030, f_5c) == 0x5c, "R5uB3Obj_002bc030.f_5c");
_Static_assert(offsetof(R5uB3Obj_002bc030, f_5d) == 0x5d, "R5uB3Obj_002bc030.f_5d");
#endif

/* 0x002bc388: teardown chain. */
typedef struct R5uB3Vt_002bc388 R5uB3Vt_002bc388;
typedef struct R5uB3Obj_002bc388 R5uB3Obj_002bc388;
typedef struct R5uB3SubVt_002bc388 R5uB3SubVt_002bc388;
typedef struct R5uB3Sub_002bc388 R5uB3Sub_002bc388;
typedef void (*GtFn_R5uB3Vt_002bc388_f_c)(void *, void *);
typedef void (*GtFn_R5uB3Vt_002bc388_f_10)(void *, void *);
struct R5uB3Vt_002bc388 {
    u8 pad_0[0x0c];
    GT_FNPTR32(GtFn_R5uB3Vt_002bc388_f_c) f_c;
    GT_FNPTR32(GtFn_R5uB3Vt_002bc388_f_10) f_10;
};
struct R5uB3Obj_002bc388 {
    GT_PTR32(R5uB3Vt_002bc388) f_0;
    u8 pad_4[4];
    GT_PTR32(R5uB3Sub_002bc388) f_8;
    u8 pad_c[4];
    u32 f_10;
};
typedef void *(*GtFn_R5uB3SubVt_002bc388_f_8)(void *);
struct R5uB3SubVt_002bc388 {
    u8 pad_0[8];
    GT_FNPTR32(GtFn_R5uB3SubVt_002bc388_f_8) f_8;
};
struct R5uB3Sub_002bc388 {
    GT_PTR32(R5uB3SubVt_002bc388) f_0;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Vt_002bc388, f_c) == 0x0c, "R5uB3Vt_002bc388.f_c");
_Static_assert(offsetof(R5uB3Vt_002bc388, f_10) == 0x10, "R5uB3Vt_002bc388.f_10");
_Static_assert(offsetof(R5uB3Obj_002bc388, f_0) == 0x00, "R5uB3Obj_002bc388.f_0");
_Static_assert(offsetof(R5uB3Obj_002bc388, f_8) == 0x08, "R5uB3Obj_002bc388.f_8");
_Static_assert(offsetof(R5uB3Obj_002bc388, f_10) == 0x10, "R5uB3Obj_002bc388.f_10");
_Static_assert(offsetof(R5uB3SubVt_002bc388, f_8) == 0x08, "R5uB3SubVt_002bc388.f_8");
_Static_assert(offsetof(R5uB3Sub_002bc388, f_0) == 0x00, "R5uB3Sub_002bc388.f_0");
_Static_assert(sizeof(R5uB3Sub_002bc388) == 4, "R5uB3Sub_002bc388");
#endif

/* 0x002bebd8: global audio hook shutdown. */
typedef struct R5uB3Cb_004fbca8 R5uB3Cb_004fbca8;
typedef struct R5uB3Vt_004fbca0 R5uB3Vt_004fbca0;
typedef struct R5uB3Obj_004fbca0 R5uB3Obj_004fbca0;
typedef void (*GtFn_R5uB3Cb_004fbca8_f_0)(u32);
struct R5uB3Cb_004fbca8 {
    GT_FNPTR32(GtFn_R5uB3Cb_004fbca8_f_0) f_0;
    u32 f_4;
};
typedef void (*GtFn_R5uB3Vt_004fbca0_f_58)(void *);
struct R5uB3Vt_004fbca0 {
    u8 pad_0[0x58];
    GT_FNPTR32(GtFn_R5uB3Vt_004fbca0_f_58) f_58;
};
struct R5uB3Obj_004fbca0 {
    GT_PTR32(R5uB3Vt_004fbca0) f_0;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB3Cb_004fbca8, f_0) == 0x00, "R5uB3Cb_004fbca8.f_0");
_Static_assert(offsetof(R5uB3Cb_004fbca8, f_4) == 0x04, "R5uB3Cb_004fbca8.f_4");
_Static_assert(offsetof(R5uB3Vt_004fbca0, f_58) == 0x58, "R5uB3Vt_004fbca0.f_58");
_Static_assert(offsetof(R5uB3Obj_004fbca0, f_0) == 0x00, "R5uB3Obj_004fbca0.f_0");
_Static_assert(sizeof(R5uB3Obj_004fbca0) == 4, "R5uB3Obj_004fbca0");
#endif

extern GT_PTR32(R5uB3Node_00573188) r5u_ptr_00573188;
extern u8 r5u_data_0048c5f4[];
extern GT_PTR32(R5uB3Cb_004fbca8) r5u_ptr_004fbca8;
extern u32 r5u_data_004fbca4;
extern GT_PTR32(R5uB3Obj_004fbca0) r5u_ptr_004fbca0;
extern u8 r5u_str_004ae568[];
extern u8 r5u_str_004af1e0[];
extern u8 r5u_str_004af25c[];
extern u8 r5u_str_004af2d4[];

extern void r5u_callee_00257b7c(void *object);
extern void r5u_callee_003304e0(void *object);
extern void r5u_callee_0033057c(void *object);
extern void r5u_callee_00375a88(void *dst, void *src, u32 len);
extern void r5u_callee_00311b10(void *object, void *field, s32 value);
extern void r5u_callee_00330888(void *object);
extern u32 r5u_callee_00330b24(void *object);
extern void r5u_callee_002bebac(u32 value);

void *r5u_b3_00297e40(void *dst, R5uB3Base_00297e40 *base, u32 index);
void *r5u_b3_00298014(void *dst, R5uB3Base_00298014 *base, u32 index);
void r5u_b3_0029da28(R5uB3Obj_0029da28 *object, u16 *out);
void r5u_b3_0029f040(GT_PTR32(R5uB3Node_0029f040) *list, u32 value);
void r5u_b3_002a7da4(u32 unused, R5uB3Data_002a7da4 *data, GT_PTR32(R5uB3Obj_002a7da4) *slot);
void r5u_b3_002a826c(u32 unused, R5uB3Data_002a826c *data, GT_PTR32(R5uB3Obj_002a826c) *slot);
void r5u_b3_002a8738(u32 unused, R5uB3Data_002a8738 *data, GT_PTR32(R5uB3Obj_002a8738) *slot);
void r5u_b3_002abe14(R5uB3Obj_002abe14 *object, u32 index, void *source, u32 length);
void r5u_b3_002ad598(R5uB3Obj_002ad598 *object, u32 index, void *source, u32 length);
void r5u_b3_002b6964(void *unused, R5uB3Arg_002b6964 *arg, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r5u_b3_002b69ac(void *unused, R5uB3Arg_002b6964 *arg, u32 value, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r5u_b3_002b69d8(void *unused, R5uB3Arg_002b6964 *arg, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
u32 r5u_b3_002b7550(R5uB3VirtualSlot *slot);
u32 r5u_b3_002b7ae0(R5uB3VirtualSlot *slot, u32 value2, u32 value3);
u32 r5u_b3_002b7b20(R5uB3VirtualSlot *slot, u32 value2);
u8 *r5u_b3_002b7b60(R5uB3VirtualSlot *slot);
void r5u_b3_002b7c64(void);
u32 r5u_b3_002bc030(R5uB3Obj_002bc030 *object);
void *r5u_b3_002bc388(R5uB3Obj_002bc388 *object, u32 value2);
void r5u_b3_002bebd8(void);

#endif

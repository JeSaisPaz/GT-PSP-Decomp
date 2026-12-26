/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 10 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B10_H
#define GT_R5U_B10_H
#include "../include/gt_types.h"

/* 0x00570fd0/0x00570fdc: shared empty string representation and its text data. */
typedef struct R5uB10StringRep R5uB10StringRep;
struct __attribute__((packed)) R5uB10StringRep {
  u32 length;
  u32 capacity;
  s32 refs;
  u8 chars[1];
};
extern u8 r5u_data_00570fd0[];
extern u8 r5u_data_00570fdc[];
extern s32 r5u_callee_0035c804(void *refs, s32 delta);
extern void r5u_callee_0038142c(void *rep, void *alloc_tmp);
static __inline__ void r5u_b10_release_string(u8 *text, u8 *alloc_tmp)
{
  R5uB10StringRep *rep;
  if (text == 0)
  {
    return;
  }
  rep = (R5uB10StringRep *)(text - 0xc);
  if ((u8 *)rep != r5u_data_00570fd0 &&
      r5u_callee_0035c804(&rep->refs, -1) < 1)
  {
    r5u_callee_0038142c(rep, alloc_tmp);
  }
}

/* 0x002a32cc: append one encoded scalar/float/double to a string sink. */
typedef struct R5uB10FmtVt_002a32cc R5uB10FmtVt_002a32cc;
typedef struct R5uB10FmtObj_002a32cc R5uB10FmtObj_002a32cc;
typedef struct R5uB10FmtSlot_002a32cc R5uB10FmtSlot_002a32cc;
typedef u64 (*GtFn_R5uB10FmtVt_002a32cc_f_50)(R5uB10FmtObj_002a32cc *, void *, void *);
typedef float (*GtFn_R5uB10FmtVt_002a32cc_f_54)(R5uB10FmtObj_002a32cc *);
typedef u64 (*GtFn_R5uB10FmtVt_002a32cc_f_58)(R5uB10FmtObj_002a32cc *, void *);
struct R5uB10FmtVt_002a32cc {
  u8 pad_0[0x50];
  GT_FNPTR32(GtFn_R5uB10FmtVt_002a32cc_f_50) f_50;
  GT_FNPTR32(GtFn_R5uB10FmtVt_002a32cc_f_54) f_54;
  GT_FNPTR32(GtFn_R5uB10FmtVt_002a32cc_f_58) f_58;
};
struct R5uB10FmtObj_002a32cc {
  GT_PTR32(R5uB10FmtVt_002a32cc) f_0;
};
struct R5uB10FmtSlot_002a32cc {
  GT_PTR32(R5uB10FmtObj_002a32cc) f_0;
};
extern void r5u_callee_003ead1c(void *output, const u8 *bytes, u32 length);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB10FmtVt_002a32cc, f_50) == 0x50, "R5uB10FmtVt_002a32cc.f_50");
_Static_assert(offsetof(R5uB10FmtVt_002a32cc, f_54) == 0x54, "R5uB10FmtVt_002a32cc.f_54");
_Static_assert(offsetof(R5uB10FmtVt_002a32cc, f_58) == 0x58, "R5uB10FmtVt_002a32cc.f_58");
#endif

/* 0x002aa3e0: dump a value node list. */
typedef struct R5uB10DumpObj_002aa3e0 R5uB10DumpObj_002aa3e0;
typedef struct R5uB10DumpVt_002aa3e0 R5uB10DumpVt_002aa3e0;
typedef struct R5uB10ListNode_002aa3e0 R5uB10ListNode_002aa3e0;
typedef void (*GtFn_R5uB10DumpVt_002aa3e0_f_18)(R5uB10DumpObj_002aa3e0 *, void *);
typedef void (*GtFn_R5uB10DumpVt_002aa3e0_f_20)(GT_PTR32(R5uB10DumpObj_002aa3e0) *, R5uB10DumpObj_002aa3e0 *, R5uB10ListNode_002aa3e0 *, void *, void *, void *, float);
struct R5uB10DumpVt_002aa3e0 {
  u8 pad_0[0x18];
  GT_FNPTR32(GtFn_R5uB10DumpVt_002aa3e0_f_18) f_18;
  u8 pad_1c[4];
  GT_FNPTR32(GtFn_R5uB10DumpVt_002aa3e0_f_20) f_20;
};
struct R5uB10DumpObj_002aa3e0 {
  GT_PTR32(R5uB10DumpVt_002aa3e0) f_0;
};
struct R5uB10ListNode_002aa3e0 {
  GT_PTR32(R5uB10ListNode_002aa3e0) f_0;
  GT_PTR32(R5uB10ListNode_002aa3e0) f_4;
  GT_PTR32(R5uB10DumpObj_002aa3e0) f_8;
};
extern void r5u_callee_00257b7c(const char *message);
extern const char r5u_str_004af0b0[];
extern void r5u_callee_002579ec(void *slot);
extern void r5u_callee_00431220(void *head);
extern const char r5u_str_004af974[];
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB10DumpVt_002aa3e0, f_18) == 0x18, "R5uB10DumpVt_002aa3e0.f_18");
_Static_assert(offsetof(R5uB10DumpVt_002aa3e0, f_20) == 0x20, "R5uB10DumpVt_002aa3e0.f_20");
_Static_assert(offsetof(R5uB10ListNode_002aa3e0, f_8) == 8, "R5uB10ListNode_002aa3e0.f_8");
#endif

/* 0x002c572c: select a localized play name for an entry index. */
typedef struct R5uB10PlayNameEntry_002c572c R5uB10PlayNameEntry_002c572c;
typedef struct R5uB10PlayNameInner_002c572c R5uB10PlayNameInner_002c572c;
typedef struct R5uB10PlayNameList_002c572c R5uB10PlayNameList_002c572c;
struct R5uB10PlayNameEntry_002c572c {
  u8 pad_0[0x10];
  s32 f_10;
};
struct R5uB10PlayNameInner_002c572c {
  u8 pad_0[0x30];
  GT_PTR32(GT_PTR32(R5uB10PlayNameEntry_002c572c)) f_30;
  GT_PTR32(GT_PTR32(R5uB10PlayNameEntry_002c572c)) f_34;
};
struct R5uB10PlayNameList_002c572c {
  u32 f_0;
  GT_PTR32(R5uB10PlayNameInner_002c572c) f_4;
};
extern s32 r5u_callee_002d8988(s32 resource, void *names);
extern void r5u_callee_00378830(char *dst, const char *src, u32 size);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB10PlayNameEntry_002c572c, f_10) == 0x10, "R5uB10PlayNameEntry_002c572c.f_10");
_Static_assert(offsetof(R5uB10PlayNameInner_002c572c, f_30) == 0x30, "R5uB10PlayNameInner_002c572c.f_30");
_Static_assert(offsetof(R5uB10PlayNameInner_002c572c, f_34) == 0x34, "R5uB10PlayNameInner_002c572c.f_34");
#endif

/* 0x002c5b54: register a play resource in a group. */
typedef struct R5uB10PlayDesc_002c5b54 R5uB10PlayDesc_002c5b54;
typedef struct R5uB10PlayEntryVt_002c5b54 R5uB10PlayEntryVt_002c5b54;
typedef struct R5uB10PlayEntry_002c5b54 R5uB10PlayEntry_002c5b54;
typedef struct R5uB10PlayVector_002c5b54 R5uB10PlayVector_002c5b54;
typedef struct R5uB10PlayGroup_002c5b54 R5uB10PlayGroup_002c5b54;
struct R5uB10PlayDesc_002c5b54 {
  s32 f_0;
  u32 f_4;
};
typedef void (*GtFn_R5uB10PlayEntryVt_002c5b54_f_4)(R5uB10PlayEntry_002c5b54 *);
struct R5uB10PlayEntryVt_002c5b54 {
  u8 pad_0[4];
  GT_FNPTR32(GtFn_R5uB10PlayEntryVt_002c5b54_f_4) f_4;
};
struct R5uB10PlayEntry_002c5b54 {
  GT_PTR32(R5uB10PlayEntryVt_002c5b54) f_0;
  u32 f_4;
  u32 f_8;
  u8 f_c;
  u8 pad_d[3];
  s32 f_10;
};
struct R5uB10PlayVector_002c5b54 {
  GT_PTR32(GT_PTR32(R5uB10PlayEntry_002c5b54)) f_0;
  GT_PTR32(GT_PTR32(R5uB10PlayEntry_002c5b54)) f_4;
  GT_PTR32(GT_PTR32(R5uB10PlayEntry_002c5b54)) f_8;
};
struct R5uB10PlayGroup_002c5b54 {
  u8 pad_0[0x10];
  s32 f_10;
  s32 f_14;
  u8 pad_18[0x10];
  GT_PTR32(void) f_28;
  GT_PTR32(R5uB10PlayGroup_002c5b54) f_2c;
  R5uB10PlayVector_002c5b54 f_vec;
  u32 f_3c;
};
extern void *r5u_callee_002c59a4(s32 low, s32 high);
extern void *r5u_callee_002c59f4(s32 low, s32 high);
extern void r5u_callee_002c5240(void *group);
extern void *r5u_callee_0035e344(u32 size);
extern void r5u_callee_002d1590(R5uB10PlayEntry_002c5b54 *entry);
extern u32 r5u_callee_002d1524(R5uB10PlayEntry_002c5b54 *entry, R5uB10PlayDesc_002c5b54 *desc);
extern void r5u_callee_002d142c(R5uB10PlayEntry_002c5b54 *entry);
extern void r5u_callee_002cf6ac(void *group, s32 count);
extern void r5u_callee_002c563c(void *group, s32 resource, void *names, s32 count, s32 a, s32 b);
extern void r5u_callee_0043912c(R5uB10PlayVector_002c5b54 *vec, GT_PTR32(R5uB10PlayEntry_002c5b54) *end, GT_PTR32(R5uB10PlayEntry_002c5b54) *value);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB10PlayEntry_002c5b54, f_10) == 0x10, "R5uB10PlayEntry_002c5b54.f_10");
_Static_assert(sizeof(R5uB10PlayEntry_002c5b54) == 0x14, "R5uB10PlayEntry_002c5b54");
_Static_assert(offsetof(R5uB10PlayGroup_002c5b54, f_28) == 0x28, "R5uB10PlayGroup_002c5b54.f_28");
_Static_assert(offsetof(R5uB10PlayGroup_002c5b54, f_vec) == 0x30, "R5uB10PlayGroup_002c5b54.f_vec");
#endif

/* 0x002c7910/0x002c8704: system parameter structs and shared region mapping. */
static __inline__ u32 r5u_b10_language_from_region(u32 value)
{
  if (value == 1 || value == 2)
  {
    return 1;
  }
  if (value >= 3 && value <= 12)
  {
    return value - 1;
  }
  return 0;
}
typedef struct R5uB10SysParams_002c7910 R5uB10SysParams_002c7910;
struct R5uB10SysParams_002c7910 {
  u32 f_0;
  u32 f_4;
  s32 f_8;
  u32 f_c;
  u32 f_10;
  u32 f_14;
  u32 f_18;
  u32 f_1c;
  u32 f_20;
  u32 f_24;
  u32 f_28;
  u32 f_2c;
  u32 f_30;
  u32 f_34;
  u32 f_38;
  u32 f_3c;
  u32 f_40;
};
typedef struct R5uB10MgrVt_002c8704 R5uB10MgrVt_002c8704;
typedef struct R5uB10Mgr_002c8704 R5uB10Mgr_002c8704;
typedef void (*GtFn_R5uB10MgrVt_002c8704_f_1c)(R5uB10Mgr_002c8704 *);
struct R5uB10MgrVt_002c8704 {
  u8 pad_0[0x1c];
  GT_FNPTR32(GtFn_R5uB10MgrVt_002c8704_f_1c) f_1c;
};
struct R5uB10Mgr_002c8704 {
  GT_PTR32(R5uB10MgrVt_002c8704) f_0;
  u8 pad_4[0x5c];
  u8 f_60[0x2c];
  u8 f_8c;
  u8 pad_8d[3];
  s32 f_90;
  s32 f_94;
  s32 f_98;
  s32 f_9c;
  s32 f_a0;
  s32 f_a4;
  s32 f_a8;
  s32 f_ac;
  s32 f_b0;
  u8 pad_b4[0x18];
  s32 f_cc;
  s32 f_d0;
  char f_d4[0x200];
  s32 f_2d4;
  s32 f_2d8;
  u8 f_2dc;
  u8 pad_2dd[0x3f];
  u8 f_31c;
};
extern u32 r5u_data_00565524;
extern void r5u_callee_00332018(void *dst, u32 value, u32 size);
extern s32 r5u_callee_0032a314(u32 value1, s32 value2);
extern s32 r5u_callee_002c8640(void *manager);
extern void r5u_callee_00330888(void *lock);
extern void r5u_callee_00330b24(void *lock);
#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R5uB10SysParams_002c7910) == 0x44, "R5uB10SysParams_002c7910");
_Static_assert(offsetof(R5uB10MgrVt_002c8704, f_1c) == 0x1c, "R5uB10MgrVt_002c8704.f_1c");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_60) == 0x60, "R5uB10Mgr_002c8704.f_60");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_8c) == 0x8c, "R5uB10Mgr_002c8704.f_8c");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_90) == 0x90, "R5uB10Mgr_002c8704.f_90");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_cc) == 0xcc, "R5uB10Mgr_002c8704.f_cc");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_d0) == 0xd0, "R5uB10Mgr_002c8704.f_d0");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_d4) == 0xd4, "R5uB10Mgr_002c8704.f_d4");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_2d4) == 0x2d4, "R5uB10Mgr_002c8704.f_2d4");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_2d8) == 0x2d8, "R5uB10Mgr_002c8704.f_2d8");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_2dc) == 0x2dc, "R5uB10Mgr_002c8704.f_2dc");
_Static_assert(offsetof(R5uB10Mgr_002c8704, f_31c) == 0x31c, "R5uB10Mgr_002c8704.f_31c");
#endif

/* 0x002cabc4/0x002cacfc: PSMF decoder constructor. */
typedef struct R5uB10PsmfNode_002cabc4 R5uB10PsmfNode_002cabc4;
typedef struct R5uB10Psmf_002cabc4 R5uB10Psmf_002cabc4;
struct R5uB10PsmfNode_002cabc4 {
  u32 f_0;
};
struct R5uB10Psmf_002cabc4 {
  GT_PTR32(void) f_0;
  u8 f_4[0x14];
  u8 f_18[0x14];
  u8 f_2c[0x14];
  u8 f_40[0x120];
  u8 f_160;
  u8 f_161;
  u8 f_162;
  u8 f_163;
  u8 f_164[0xdc];
  R5uB10PsmfNode_002cabc4 f_240;
  GT_PTR32(R5uB10PsmfNode_002cabc4) f_244;
  u8 pad_248[0xb8];
  u32 f_300;
  u8 pad_304[8];
  u32 f_30c;
  u8 pad_310[4];
  u32 f_314;
  u8 pad_318[4];
  u32 f_31c;
  u8 pad_320[8];
  u32 f_328;
  u32 f_32c;
  u32 f_330;
  u8 f_334[0x2c];
  u8 f_360[0x2c];
  u8 f_38c[0x2c];
  u8 f_3b8[0x68];
  u8 f_420[0x28];
  u8 f_448[0x2c];
  u8 f_474[0x2c];
  u8 f_4a0[0x70];
  u32 f_510;
  s32 f_514;
  u32 f_518;
};
extern u8 r5u_data_004d2b28[];
extern const char r5u_str_004b09d4[];
extern void r5u_callee_0032ae10(void *object, u32 value1, u32 value2);
extern void r5u_callee_0032add4(void *object, const char *text);
extern void r5u_callee_00308c04(void *object);
extern void r5u_callee_003304b0(void *object);
extern void r5u_callee_00324d34(void *object);
extern void r5u_callee_0032aeb8(void *object);
extern int sceMpegInit(void);
extern s32 sceUtilityGetSystemParamInt(s32 param, s32 *value);
static __inline__ void r5u_b10_construct_psmf_002cabc4(R5uB10Psmf_002cabc4 *object)
{
  GT_STORE_P(object->f_0 , r5u_data_004d2b28);
  r5u_callee_0032ae10(object->f_4, 2, 0x300);
  r5u_callee_0032ae10(object->f_18, 2, 0x303);
  r5u_callee_0032add4(object->f_2c, r5u_str_004b09d4);
  r5u_callee_00308c04(object->f_40);
  object->f_160 = 0;
  object->f_162 = 0;
  r5u_callee_003304b0(object->f_164);
  GT_STORE_P(object->f_244 , &object->f_240);
  object->f_300 = 0;
  object->f_30c = 0;
  object->f_314 = 0;
  object->f_31c = 0;
  object->f_328 = 0;
  object->f_32c = 0;
  object->f_330 = 0;
  r5u_callee_00324d34(object->f_334);
  r5u_callee_00324d34(object->f_360);
  r5u_callee_00324d34(object->f_38c);
  r5u_callee_003304b0(object->f_3b8);
  r5u_callee_003304b0(object->f_420);
  r5u_callee_00324d34(object->f_448);
  r5u_callee_00324d34(object->f_474);
  r5u_callee_003304b0(object->f_4a0);
  object->f_510 = 4;
  object->f_514 = -1;
  object->f_518 = 0;
  r5u_callee_0032aeb8(object->f_4);
  r5u_callee_0032aeb8(object->f_18);
  r5u_callee_0032aeb8(object->f_2c);
  sceMpegInit();
  object->f_240.f_0 = 0;
}
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_160) == 0x160, "R5uB10Psmf_002cabc4.f_160");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_164) == 0x164, "R5uB10Psmf_002cabc4.f_164");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_240) == 0x240, "R5uB10Psmf_002cabc4.f_240");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_244) == 0x244, "R5uB10Psmf_002cabc4.f_244");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_300) == 0x300, "R5uB10Psmf_002cabc4.f_300");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_31c) == 0x31c, "R5uB10Psmf_002cabc4.f_31c");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_334) == 0x334, "R5uB10Psmf_002cabc4.f_334");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_3b8) == 0x3b8, "R5uB10Psmf_002cabc4.f_3b8");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_448) == 0x448, "R5uB10Psmf_002cabc4.f_448");
_Static_assert(offsetof(R5uB10Psmf_002cabc4, f_510) == 0x510, "R5uB10Psmf_002cabc4.f_510");
#endif

/* 0x002c6a20: scan a directory for .edat entries. */
typedef struct R5uB10DirEnt_002c6a20 R5uB10DirEnt_002c6a20;
typedef struct R5uB10DirRecord_002c6a20 R5uB10DirRecord_002c6a20;
struct R5uB10DirEnt_002c6a20 {
  u32 f_0;
  u32 f_4;
  u32 f_8;
  u32 f_c;
  u8 pad_10[0x48];
  char f_58[256];
  u32 f_158;
  u8 pad_15c[4];
};
struct R5uB10DirRecord_002c6a20 {
  char f_0[0x40];
  u32 f_40;
};
extern const char r5u_str_004b09c0[];
extern const char r5u_str_004b09c4[];
extern const char r5u_str_004b09c8[];
extern const char r5u_str_004b09cc[];
extern int r5u_callee_00331fd8(const char *left, const char *right);
extern u32 r5u_callee_00331f60(const char *text);
extern int r5u_callee_00378598(const char *left, const char *right, u32 size);
extern u32 r5u_callee_002c6144(s32 code);
extern s32 sceIoDopen(const char *path);
extern s32 sceIoDread(s32 fd, R5uB10DirEnt_002c6a20 *entry);
extern s32 sceIoDclose(s32 fd);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB10DirEnt_002c6a20, f_8) == 8, "R5uB10DirEnt_002c6a20.f_8");
_Static_assert(offsetof(R5uB10DirEnt_002c6a20, f_58) == 0x58, "R5uB10DirEnt_002c6a20.f_58");
_Static_assert(offsetof(R5uB10DirEnt_002c6a20, f_158) == 0x158, "R5uB10DirEnt_002c6a20.f_158");
_Static_assert(sizeof(R5uB10DirEnt_002c6a20) == 0x160, "R5uB10DirEnt_002c6a20");
_Static_assert(offsetof(R5uB10DirRecord_002c6a20, f_40) == 0x40, "R5uB10DirRecord_002c6a20.f_40");
#endif

/* 0x002a6dc8: serialize map/vector state to a stream. */
typedef struct R5uB10StreamVt_002a6dc8 R5uB10StreamVt_002a6dc8;
typedef struct R5uB10Stream_002a6dc8 R5uB10Stream_002a6dc8;
typedef struct R5uB10TextSlot_002a6dc8 R5uB10TextSlot_002a6dc8;
typedef struct R5uB10MapNode_002a6dc8 R5uB10MapNode_002a6dc8;
typedef struct R5uB10MapHeader_002a6dc8 R5uB10MapHeader_002a6dc8;
typedef struct R5uB10Vector_002a6dc8 R5uB10Vector_002a6dc8;
typedef struct R5uB10Obj_002a6dc8 R5uB10Obj_002a6dc8;
typedef struct R5uB10Slot_002a6dc8 R5uB10Slot_002a6dc8;
typedef void (*GtFn_R5uB10StreamVt_002a6dc8_f_114)(R5uB10Stream_002a6dc8 *, u32);
typedef u32 (*GtFn_R5uB10StreamVt_002a6dc8_f_118)(R5uB10Stream_002a6dc8 *);
struct R5uB10StreamVt_002a6dc8 {
  u8 pad_0[0x114];
  GT_FNPTR32(GtFn_R5uB10StreamVt_002a6dc8_f_114) f_114;
  GT_FNPTR32(GtFn_R5uB10StreamVt_002a6dc8_f_118) f_118;
};
struct R5uB10Stream_002a6dc8 {
  GT_PTR32(R5uB10StreamVt_002a6dc8) f_0;
};
struct R5uB10TextSlot_002a6dc8 {
  GT_PTR32(u8) f_0;
};
struct R5uB10MapNode_002a6dc8 {
  GT_PTR32(void) f_0;
  GT_PTR32(void) f_4;
  GT_PTR32(void) f_8;
  GT_PTR32(void) f_c;
  R5uB10TextSlot_002a6dc8 f_10;
  u32 f_14;
};
struct R5uB10MapHeader_002a6dc8 {
  u32 f_0;
  GT_PTR32(void) f_4;
  GT_PTR32(R5uB10MapNode_002a6dc8) f_8;
  GT_PTR32(void) f_c;
  u32 f_10;
};
struct R5uB10Vector_002a6dc8 {
  GT_PTR32(GT_PTR32(u8)) f_0;
  GT_PTR32(GT_PTR32(u8)) f_4;
  GT_PTR32(GT_PTR32(u8)) f_8;
};
struct R5uB10Obj_002a6dc8 {
  u32 f_0;
  GT_PTR32(R5uB10Stream_002a6dc8) f_4;
  u8 pad_8[0x1c];
  R5uB10MapHeader_002a6dc8 f_map;
  R5uB10Vector_002a6dc8 f_vec;
};
struct R5uB10Slot_002a6dc8 {
  GT_PTR32(void) f_0;
};
extern u32 r5u_data_004db808;
extern void r5u_callee_002a62c0(void *object);
extern void r5u_callee_0026db00(R5uB10Stream_002a6dc8 *stream, u32 value);
extern void r5u_callee_0029dbe4(R5uB10Stream_002a6dc8 *stream, u32 value);
extern void r5u_callee_00257a78(void *dst_slot, void *src_slot);
extern void r5u_callee_00430248(void *object, void *slot);
extern void r5u_callee_0042d1e0(void *vec, void *first, void *last);
extern void r5u_callee_0042cf28(void *vec, void *pos, u32 count, void *value);
extern void r5u_callee_003815e0(void *dst_slot, void *src_slot);
extern void *r5u_callee_0035b100(void *node);
extern void r5u_callee_00384f44(void *dst_slot, void *src_slot);
extern void r5u_callee_0029dee4(void *stream, void *text_slot);
extern void r5u_callee_002a57d4(void *object);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB10StreamVt_002a6dc8, f_114) == 0x114, "R5uB10StreamVt_002a6dc8.f_114");
_Static_assert(offsetof(R5uB10StreamVt_002a6dc8, f_118) == 0x118, "R5uB10StreamVt_002a6dc8.f_118");
_Static_assert(offsetof(R5uB10MapNode_002a6dc8, f_10) == 0x10, "R5uB10MapNode_002a6dc8.f_10");
_Static_assert(offsetof(R5uB10MapNode_002a6dc8, f_14) == 0x14, "R5uB10MapNode_002a6dc8.f_14");
_Static_assert(offsetof(R5uB10MapHeader_002a6dc8, f_8) == 8, "R5uB10MapHeader_002a6dc8.f_8");
_Static_assert(offsetof(R5uB10MapHeader_002a6dc8, f_10) == 0x10, "R5uB10MapHeader_002a6dc8.f_10");
_Static_assert(offsetof(R5uB10Obj_002a6dc8, f_map) == 0x24, "R5uB10Obj_002a6dc8.f_map");
_Static_assert(offsetof(R5uB10Obj_002a6dc8, f_vec) == 0x38, "R5uB10Obj_002a6dc8.f_vec");
#endif

void r5u_b10_002a32cc(s32 code, R5uB10FmtSlot_002a32cc *slot, void *output);
void r5u_b10_002aa3e0(R5uB10DumpObj_002aa3e0 *object, void *dump, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7);
u32 r5u_b10_002c572c(void *context, char *out, s32 size, R5uB10PlayNameList_002c572c *list, s32 index);
void *r5u_b10_002c5b54(void *context, R5uB10PlayDesc_002c5b54 *desc);
u32 r5u_b10_002c7910(void *context, R5uB10SysParams_002c7910 *params);
void r5u_b10_002c8704(R5uB10Mgr_002c8704 *manager, s32 mode, s32 arg3, s32 arg4, const char *source);
void r5u_b10_002cabc4(R5uB10Psmf_002cabc4 *object);
void r5u_b10_002cacfc(R5uB10Psmf_002cabc4 *object);
u32 r5u_b10_002c6a20(void *context, const char *path, R5uB10DirRecord_002c6a20 *records, u32 capacity, u32 *count_out);
void r5u_b10_002a6dc8(R5uB10Obj_002a6dc8 *object, R5uB10Slot_002a6dc8 *value);

#endif

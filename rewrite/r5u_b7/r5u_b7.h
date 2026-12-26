/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 7 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B7_H
#define GT_R5U_B7_H
#include "../include/gt_types.h"

typedef struct R5uB7StringRep R5uB7StringRep;
struct __attribute__((packed)) R5uB7StringRep {
  u32 length;
  u32 capacity;
  s32 refs;
  u8 chars[1];
};

extern u8 r5u_data_004f2ed8[];
extern u8 r5u_data_00570fd0[];
extern u8 r5u_data_00570fdc[];
extern const char r5u_str_0048bbd8[];
extern const char r5u_str_004ae328[];
extern const char r5u_str_004ae3d4[];
extern const char r5u_str_004ae3d8[];
extern const char r5u_str_004ae3dc[];
extern const char r5u_str_004ae3e0[];
extern const char r5u_str_004ae3e4[];
extern const char r5u_str_004ae3e8[];
extern const char r5u_str_004ae3f0[];
extern const char r5u_str_004ae3f4[];
extern const char r5u_str_004ae77c[];
extern const char r5u_str_004ae784[];
extern const char r5u_str_004aea4c[];
extern const char r5u_str_004aea58[];
extern const char r5u_str_004aea68[];
extern const char r5u_str_004aef34[];
extern const char r5u_str_004aef98[];

extern s32 r5u_callee_0035c804(void *refs, s32 delta);
extern void r5u_callee_0038142c(void *rep, void *alloc_tmp);
extern void r5u_callee_00257b7c(const void *message);
extern u32 r5u_callee_002579ec(void *slot);
extern void r5u_callee_00257ad8(void *dst_slot, void *value);
extern void r5u_callee_00257a78(void *dst_slot, void *src_slot);
extern void r5u_callee_00257ab8(void *dst_slot, void *src_slot);
extern void *r5u_callee_00257c20(u32 size, u32 align);
extern void r5u_callee_002692d4(void *out_slot, void *str_slot);
extern void r5u_callee_00385054(void *dst_slot, void *src_slot);
extern void r5u_callee_00384f44(void *dst_slot, void *src_slot);
extern void *r5u_callee_002a7a8c(void *slot, const void *text);
extern void *r5u_callee_002a78f0(void *slot, u32 value);
extern void *r5u_callee_002a7710(void *dst_slot, void *src_slot);
extern void *r5u_callee_002a7540(void *slot);
extern void r5u_callee_002a75dc(void *slot);
extern void *r5u_callee_00277db0(void *object);

static __inline__ R5uB7StringRep *r5u_b7_rep(u8 *text)
{
  return (R5uB7StringRep *)(text - 0xc);
}

static __inline__ void r5u_b7_release_string(u8 *text, u8 *alloc_tmp)
{
  R5uB7StringRep *rep;
  if (text == 0)
  {
    return;
  }
  rep = r5u_b7_rep(text);
  if ((u8 *)rep != r5u_data_00570fd0 &&
      r5u_callee_0035c804(&rep->refs, -1) < 1)
  {
    r5u_callee_0038142c(rep, alloc_tmp);
  }
}

static __inline__ float r5u_b7_u32_as_float(u32 bits)
{
  union { u32 u; float f; } value;
  value.u = bits;
  return value.f;
}

/* 0x002961a0 */
typedef struct R5uB7Vt_002961a0 R5uB7Vt_002961a0;
typedef struct R5uB7Obj_002961a0 R5uB7Obj_002961a0;
typedef struct R5uB7List_002961a0 R5uB7List_002961a0;
typedef struct R5uB7Out_002961a0 R5uB7Out_002961a0;
typedef struct R5uB7StrSlot_002961a0 R5uB7StrSlot_002961a0;
typedef void (*GtFn_R5uB7Vt_002961a0_f_c)(GT_PTR32(u8) *, R5uB7Obj_002961a0 *);
struct R5uB7Vt_002961a0 {
  u8 pad_0[0xc];
  GT_FNPTR32(GtFn_R5uB7Vt_002961a0_f_c) f_c;
};
struct R5uB7Obj_002961a0 { GT_PTR32(R5uB7Vt_002961a0) f_0; };
struct R5uB7List_002961a0 {
  u8 pad_0[0x14];
  GT_PTR32(GT_PTR32(R5uB7Obj_002961a0)) f_14;
  GT_PTR32(GT_PTR32(R5uB7Obj_002961a0)) f_18;
};
struct R5uB7Out_002961a0 { GT_PTR32(R5uB7Obj_002961a0) f_0; };
struct R5uB7StrSlot_002961a0 { GT_PTR32(u8) f_0; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7Vt_002961a0, f_c) == 0x0c, "R5uB7Vt_002961a0.f_c");
_Static_assert(offsetof(R5uB7List_002961a0, f_14) == 0x14, "R5uB7List_002961a0.f_14");
_Static_assert(offsetof(R5uB7List_002961a0, f_18) == 0x18, "R5uB7List_002961a0.f_18");
#endif

/* 0x00296704 */
typedef struct R5uB7Vt_00296704 R5uB7Vt_00296704;
typedef struct R5uB7Obj_00296704 R5uB7Obj_00296704;
typedef struct R5uB7ElemVt_00296704 R5uB7ElemVt_00296704;
typedef struct R5uB7Elem_00296704 R5uB7Elem_00296704;
typedef struct R5uB7StrSlot_00296704 R5uB7StrSlot_00296704;
typedef void *(*GtFn_R5uB7Vt_00296704_f_24)(R5uB7Obj_00296704 *);
struct R5uB7Vt_00296704 {
  u8 pad_0[0x24];
  GT_FNPTR32(GtFn_R5uB7Vt_00296704_f_24) f_24;
};
struct R5uB7Obj_00296704 {
  GT_PTR32(R5uB7Vt_00296704) f_0;
  u8 pad_4[0x10];
  GT_PTR32(GT_PTR32(R5uB7Elem_00296704)) f_14;
  GT_PTR32(GT_PTR32(R5uB7Elem_00296704)) f_18;
};
typedef void (*GtFn_R5uB7ElemVt_00296704_f_c)(GT_PTR32(u8) *, R5uB7Elem_00296704 *);
struct R5uB7ElemVt_00296704 {
  u8 pad_0[0xc];
  GT_FNPTR32(GtFn_R5uB7ElemVt_00296704_f_c) f_c;
};
struct R5uB7Elem_00296704 { GT_PTR32(R5uB7ElemVt_00296704) f_0; };
struct R5uB7StrSlot_00296704 { GT_PTR32(u8) f_0; };
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7Vt_00296704, f_24) == 0x24, "R5uB7Vt_00296704.f_24");
_Static_assert(offsetof(R5uB7Obj_00296704, f_14) == 0x14, "R5uB7Obj_00296704.f_14");
_Static_assert(offsetof(R5uB7Obj_00296704, f_18) == 0x18, "R5uB7Obj_00296704.f_18");
_Static_assert(offsetof(R5uB7ElemVt_00296704, f_c) == 0x0c, "R5uB7ElemVt_00296704.f_c");
#endif

/* 0x00296cc8 */
typedef struct R5uB7Vt_00296cc8 R5uB7Vt_00296cc8;
typedef struct R5uB7Obj_00296cc8 R5uB7Obj_00296cc8;
typedef struct R5uB7Holder_00296cc8 R5uB7Holder_00296cc8;
typedef struct R5uB7Target_00296cc8 R5uB7Target_00296cc8;
typedef u32 (*GtFn_R5uB7Vt_00296cc8_f_7c)(R5uB7Obj_00296cc8 *);
typedef void (*GtFn_R5uB7Vt_00296cc8_f_84)(void *, R5uB7Obj_00296cc8 *, u32);
struct R5uB7Vt_00296cc8 {
  u8 pad_0[0x7c];
  GT_FNPTR32(GtFn_R5uB7Vt_00296cc8_f_7c) f_7c;
  u8 pad_80[4];
  GT_FNPTR32(GtFn_R5uB7Vt_00296cc8_f_84) f_84;
};
struct R5uB7Obj_00296cc8 { GT_PTR32(R5uB7Vt_00296cc8) f_0; };
struct R5uB7Holder_00296cc8 { GT_PTR32(R5uB7Obj_00296cc8) f_0; };
struct R5uB7Target_00296cc8 {
  u8 pad_0[0x14];
  GT_PTR32(GT_PTR32(void)) f_14;
  GT_PTR32(GT_PTR32(void)) f_18;
  GT_PTR32(GT_PTR32(void)) f_1c;
};
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7Vt_00296cc8, f_7c) == 0x7c, "R5uB7Vt_00296cc8.f_7c");
_Static_assert(offsetof(R5uB7Vt_00296cc8, f_84) == 0x84, "R5uB7Vt_00296cc8.f_84");
_Static_assert(offsetof(R5uB7Target_00296cc8, f_14) == 0x14, "R5uB7Target_00296cc8.f_14");
_Static_assert(offsetof(R5uB7Target_00296cc8, f_18) == 0x18, "R5uB7Target_00296cc8.f_18");
_Static_assert(offsetof(R5uB7Target_00296cc8, f_1c) == 0x1c, "R5uB7Target_00296cc8.f_1c");
#endif

/* 0x0029c690 */
typedef struct R5uB7Module_0029c690 R5uB7Module_0029c690;
typedef struct R5uB7Vt_0029c690 R5uB7Vt_0029c690;
typedef struct R5uB7Obj_0029c690 R5uB7Obj_0029c690;
typedef struct R5uB7Adhoc_0029c690 R5uB7Adhoc_0029c690;
typedef void (*GtFn_R5uB7Vt_0029c690_f_cc)(R5uB7Obj_0029c690 *, u32, u32, u32);
struct R5uB7Vt_0029c690 {
  u8 pad_0[0xcc];
  GT_FNPTR32(GtFn_R5uB7Vt_0029c690_f_cc) f_cc;
};
struct R5uB7Obj_0029c690 { GT_PTR32(R5uB7Vt_0029c690) f_0; };
struct R5uB7Module_0029c690 { GT_PTR32(void) f_0; };
struct R5uB7Adhoc_0029c690 { GT_PTR32(void) f_0; };
extern s32 r5u_callee_00265530(void *text_slot);
extern void r5u_callee_00299d14(void *state_slot);
extern GT_PTR32(R5uB7Module_0029c690) *r5u_callee_00297d30(void *state);
extern void r5u_callee_00265b3c(void *string_slot, void *name);
extern void r5u_callee_00277fd0(void *module, void *holder_slot, void *string_slot);
extern void r5u_callee_00265d68(void *string_slot);
extern void r5u_callee_00381798(void *vec, void *new_end, void *old_end);
extern void r5u_callee_00381f30(void *vec, void *pos, u32 count, void *value);
extern void r5u_callee_00272aa0(void *slot);
extern void r5u_callee_00381eb8(void *slot, const void *text, void *alloc_tmp);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7Vt_0029c690, f_cc) == 0xcc, "R5uB7Vt_0029c690.f_cc");
#endif

/* 0x0029d5c0 */
typedef struct R5uB7Stream_0029d5c0 R5uB7Stream_0029d5c0;
typedef struct R5uB7StreamVt_0029d5c0 R5uB7StreamVt_0029d5c0;
typedef struct R5uB7OutSlot_0029d5c0 R5uB7OutSlot_0029d5c0;
typedef u32 (*GtFn_R5uB7StreamVt_0029d5c0_f_d8)(R5uB7Stream_0029d5c0 *);
typedef void *(*GtFn_R5uB7StreamVt_0029d5c0_f_dc)(R5uB7Stream_0029d5c0 *, u32);
struct R5uB7StreamVt_0029d5c0 {
  u8 pad_0[0xd8];
  GT_FNPTR32(GtFn_R5uB7StreamVt_0029d5c0_f_d8) f_d8;
  GT_FNPTR32(GtFn_R5uB7StreamVt_0029d5c0_f_dc) f_dc;
};
struct R5uB7Stream_0029d5c0 { GT_PTR32(R5uB7StreamVt_0029d5c0) f_0; };
struct R5uB7OutSlot_0029d5c0 { GT_PTR32(void) f_0; };
typedef struct R5uB7Obj44_0029d5c0 R5uB7Obj44_0029d5c0;
typedef struct R5uB7Obj50_0029d5c0 R5uB7Obj50_0029d5c0;
struct R5uB7Obj44_0029d5c0 {
  u32 f_0;
  u8 f_4;
  u8 pad_5[3];
  GT_PTR32(void) f_8;
};
struct R5uB7Obj50_0029d5c0 {
  u32 f_0;
  u32 f_4;
  u32 f_8;
};
extern void r5u_callee_0028a85c(void *object);
extern void r5u_callee_002675e0(void *stream_slot, void *text_slot);
extern void r5u_callee_002650e4(void *obj_slot, void *stream_slot);
extern void r5u_callee_00272764(void *object, void *src_slot);
extern void r5u_callee_00272724(void *object, void *string_slot);
extern void r5u_callee_002891e0(void *compiler, void *arg2, void *arg3);
extern void r5u_callee_00271a88(void *object);
extern void r5u_callee_002910d0(void *out_slot, void *data, u32 length, u32 flag);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7StreamVt_0029d5c0, f_d8) == 0xd8, "R5uB7StreamVt_0029d5c0.f_d8");
_Static_assert(offsetof(R5uB7StreamVt_0029d5c0, f_dc) == 0xdc, "R5uB7StreamVt_0029d5c0.f_dc");
_Static_assert(offsetof(R5uB7Obj44_0029d5c0, f_4) == 0x04, "R5uB7Obj44_0029d5c0.f_4");
_Static_assert(offsetof(R5uB7Obj44_0029d5c0, f_8) == 0x08, "R5uB7Obj44_0029d5c0.f_8");
_Static_assert(sizeof(R5uB7Obj44_0029d5c0) == 0x0c, "R5uB7Obj44_0029d5c0");
#endif

/* 0x002a2664 */
typedef struct R5uB7Map_002a2664 R5uB7Map_002a2664;
typedef struct R5uB7Stream_002a2664 R5uB7Stream_002a2664;
typedef struct R5uB7MapNode_002a2664 R5uB7MapNode_002a2664;
typedef struct R5uB7Pair_002a2664 R5uB7Pair_002a2664;
typedef struct R5uB7StrSlot_002a2664 R5uB7StrSlot_002a2664;
struct R5uB7Map_002a2664 {
  u8 pad_0[4];
  u8 f_4;
  u8 pad_5[0xf];
};
struct R5uB7Stream_002a2664 {
  u32 f_0;
  R5uB7Map_002a2664 f_4;
  u32 f_18;
};
struct R5uB7MapNode_002a2664 {
  u8 pad_0[0x14];
  u32 f_14;
};
struct R5uB7Pair_002a2664 {
  GT_PTR32(u8) f_0;
  u32 f_4;
};
struct R5uB7StrSlot_002a2664 { GT_PTR32(u8) f_0; };
extern void *r5u_callee_00409a48(void *map, void *key_slot);
extern u64 r5u_callee_00409ef8(void *map, void *entry);
extern void r5u_callee_002a1e90(void *stream, u32 value);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7Stream_002a2664, f_4) == 0x04, "R5uB7Stream_002a2664.f_4");
_Static_assert(offsetof(R5uB7Stream_002a2664, f_18) == 0x18, "R5uB7Stream_002a2664.f_18");
_Static_assert(offsetof(R5uB7MapNode_002a2664, f_14) == 0x14, "R5uB7MapNode_002a2664.f_14");
_Static_assert(offsetof(R5uB7Pair_002a2664, f_4) == 0x04, "R5uB7Pair_002a2664.f_4");
#endif

/* 0x002a2a4c */
typedef struct R5uB7Node_002a2a4c R5uB7Node_002a2a4c;
typedef struct R5uB7Stream_002a2a4c R5uB7Stream_002a2a4c;
struct R5uB7Node_002a2a4c {
  u8 pad_0[0x10];
  GT_PTR32(u8) f_10;
  u32 f_14;
};
struct R5uB7Stream_002a2a4c {
  u32 f_0;
  u8 f_4[4];
  u8 f_8;
  u8 pad_9[3];
  u8 pad_c[4];
  GT_PTR32(R5uB7Node_002a2a4c) f_10;
  u8 pad_14[4];
  u32 f_18;
  GT_PTR32(GT_PTR32(u8)) f_1c;
  GT_PTR32(GT_PTR32(u8)) f_20;
  GT_PTR32(GT_PTR32(u8)) f_24;
};
extern void r5u_callee_0042d1e0(void *vec, void *first, void *last);
extern void r5u_callee_0042cf28(void *vec, void *pos, u32 count, void *value);
extern void r5u_callee_003815e0(void *dst_slot, void *src_slot);
extern void *r5u_callee_0035b100(void *node);
extern void r5u_callee_002a2178(void *stream, void *slot);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7Node_002a2a4c, f_10) == 0x10, "R5uB7Node_002a2a4c.f_10");
_Static_assert(offsetof(R5uB7Node_002a2a4c, f_14) == 0x14, "R5uB7Node_002a2a4c.f_14");
_Static_assert(offsetof(R5uB7Stream_002a2a4c, f_10) == 0x10, "R5uB7Stream_002a2a4c.f_10");
_Static_assert(offsetof(R5uB7Stream_002a2a4c, f_18) == 0x18, "R5uB7Stream_002a2a4c.f_18");
_Static_assert(offsetof(R5uB7Stream_002a2a4c, f_1c) == 0x1c, "R5uB7Stream_002a2a4c.f_1c");
_Static_assert(offsetof(R5uB7Stream_002a2a4c, f_20) == 0x20, "R5uB7Stream_002a2a4c.f_20");
_Static_assert(offsetof(R5uB7Stream_002a2a4c, f_24) == 0x24, "R5uB7Stream_002a2a4c.f_24");
#endif

/* 0x002a2e38 */
typedef struct R5uB7Array_002a2e38 R5uB7Array_002a2e38;
typedef struct R5uB7ArraySlot_002a2e38 R5uB7ArraySlot_002a2e38;
typedef struct R5uB7Cursor_002a2e38 R5uB7Cursor_002a2e38;
struct R5uB7Array_002a2e38 {
  u8 pad_0[0x14];
  GT_PTR32(GT_PTR32(void)) f_14;
  GT_PTR32(GT_PTR32(void)) f_18;
  GT_PTR32(GT_PTR32(void)) f_1c;
};
struct R5uB7ArraySlot_002a2e38 { GT_PTR32(R5uB7Array_002a2e38) f_0; };
struct R5uB7Cursor_002a2e38 { GT_PTR32(u8) f_0; };
extern void r5u_callee_002920c0(void *out_slot, s32 value);
extern void r5u_callee_002ad9b0(void *out_slot, u32 value);
extern void r5u_callee_00287098(void *out_slot, u32, u32, u32);
extern void r5u_callee_00283eec(void *out_slot, float value);
extern void r5u_callee_00281b1c(void *out_slot, s32 value);
extern void r5u_callee_0025ba8c(void *out_slot, u32 value);
extern void r5u_callee_0027f160(void *out_slot, u64 value);
extern void r5u_callee_00259ee8(void *out_slot, void *, u32, u32);
extern void r5u_callee_0026f34c(void *out_slot, s32 value);
extern void r5u_callee_002ac22c(void *out_slot, u32 value);
extern void r5u_callee_0038603c(void *vec, void *pos, void *value);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7Array_002a2e38, f_14) == 0x14, "R5uB7Array_002a2e38.f_14");
_Static_assert(offsetof(R5uB7Array_002a2e38, f_18) == 0x18, "R5uB7Array_002a2e38.f_18");
_Static_assert(offsetof(R5uB7Array_002a2e38, f_1c) == 0x1c, "R5uB7Array_002a2e38.f_1c");
#endif

/* 0x002a31cc */
typedef struct R5uB7Vt_002a31cc R5uB7Vt_002a31cc;
typedef struct R5uB7Obj_002a31cc R5uB7Obj_002a31cc;
typedef struct R5uB7ObjSlot_002a31cc R5uB7ObjSlot_002a31cc;
typedef struct R5uB7StrSlot_002a31cc R5uB7StrSlot_002a31cc;
typedef s32 (*GtFn_R5uB7Vt_002a31cc_f_d8)(R5uB7Obj_002a31cc *);
typedef u8 *(*GtFn_R5uB7Vt_002a31cc_f_dc)(R5uB7Obj_002a31cc *, u32);
struct R5uB7Vt_002a31cc {
  u8 pad_0[0xd8];
  GT_FNPTR32(GtFn_R5uB7Vt_002a31cc_f_d8) f_d8;
  GT_FNPTR32(GtFn_R5uB7Vt_002a31cc_f_dc) f_dc;
};
struct R5uB7Obj_002a31cc { GT_PTR32(R5uB7Vt_002a31cc) f_0; };
struct R5uB7ObjSlot_002a31cc { GT_PTR32(R5uB7Obj_002a31cc) f_0; };
struct R5uB7StrSlot_002a31cc { GT_PTR32(u8) f_0; };
extern void r5u_callee_00382598(void *string_slot, u32 count, s8 ch);
extern void r5u_callee_00384ff8(void *string_slot);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7Vt_002a31cc, f_d8) == 0xd8, "R5uB7Vt_002a31cc.f_d8");
_Static_assert(offsetof(R5uB7Vt_002a31cc, f_dc) == 0xdc, "R5uB7Vt_002a31cc.f_dc");
#endif

/* 0x002b530c */
typedef struct R5uB7InnerVt_002b530c R5uB7InnerVt_002b530c;
typedef struct R5uB7Inner_002b530c R5uB7Inner_002b530c;
typedef struct R5uB7Result_002b530c R5uB7Result_002b530c;
typedef struct R5uB7Alloc_002b530c R5uB7Alloc_002b530c;
typedef struct R5uB7Arg_002b530c R5uB7Arg_002b530c;
typedef struct R5uB7Ctx_002b530c R5uB7Ctx_002b530c;
typedef void (*R5uB7Cb_002b530c)(u32 value, R5uB7Arg_002b530c *arg);
typedef R5uB7Result_002b530c *(*GtFn_R5uB7InnerVt_002b530c_f_8)(R5uB7Inner_002b530c *, void *, void *, void *, void *, void *, float, float, float, float);
struct R5uB7InnerVt_002b530c {
  u8 pad_0[8];
  GT_FNPTR32(GtFn_R5uB7InnerVt_002b530c_f_8) f_8;
};
struct R5uB7Inner_002b530c { GT_PTR32(R5uB7InnerVt_002b530c) f_0; };
struct R5uB7Result_002b530c {
  u8 pad_0[0x28];
  u32 f_28;
  u32 f_2c;
  u8 f_30;
};
struct R5uB7Alloc_002b530c {
  u8 pad_0[8];
  u32 f_8;
  u32 f_c;
};
struct R5uB7Arg_002b530c {
  u8 pad_0[0x54];
  GT_PTR32(R5uB7Inner_002b530c) f_54;
  u8 pad_58[0x50];
  u32 f_a8;
  u8 pad_ac[0xc];
  u32 f_b8;
};
struct R5uB7Ctx_002b530c {
  u8 pad_0[0x10];
  GT_PTR32(R5uB7Alloc_002b530c) f_10;
  GT_FNPTR32(R5uB7Cb_002b530c) f_14;
  u32 f_18;
};
extern void r5u_callee_002b5168(void *target, u32 size);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB7InnerVt_002b530c, f_8) == 0x08, "R5uB7InnerVt_002b530c.f_8");
_Static_assert(offsetof(R5uB7Result_002b530c, f_28) == 0x28, "R5uB7Result_002b530c.f_28");
_Static_assert(offsetof(R5uB7Result_002b530c, f_2c) == 0x2c, "R5uB7Result_002b530c.f_2c");
_Static_assert(offsetof(R5uB7Result_002b530c, f_30) == 0x30, "R5uB7Result_002b530c.f_30");
_Static_assert(offsetof(R5uB7Alloc_002b530c, f_8) == 0x08, "R5uB7Alloc_002b530c.f_8");
_Static_assert(offsetof(R5uB7Alloc_002b530c, f_c) == 0x0c, "R5uB7Alloc_002b530c.f_c");
_Static_assert(offsetof(R5uB7Arg_002b530c, f_54) == 0x54, "R5uB7Arg_002b530c.f_54");
_Static_assert(offsetof(R5uB7Arg_002b530c, f_a8) == 0xa8, "R5uB7Arg_002b530c.f_a8");
_Static_assert(offsetof(R5uB7Arg_002b530c, f_b8) == 0xb8, "R5uB7Arg_002b530c.f_b8");
_Static_assert(offsetof(R5uB7Ctx_002b530c, f_10) == 0x10, "R5uB7Ctx_002b530c.f_10");
_Static_assert(offsetof(R5uB7Ctx_002b530c, f_14) == 0x14, "R5uB7Ctx_002b530c.f_14");
_Static_assert(offsetof(R5uB7Ctx_002b530c, f_18) == 0x18, "R5uB7Ctx_002b530c.f_18");
#endif

R5uB7Out_002961a0 *r5u_b7_002961a0(R5uB7Out_002961a0 *out, R5uB7List_002961a0 *list, R5uB7StrSlot_002961a0 *separator);
R5uB7StrSlot_00296704 *r5u_b7_00296704(R5uB7StrSlot_00296704 *out, R5uB7Obj_00296704 *object);
void r5u_b7_00296cc8(R5uB7Target_00296cc8 *target, R5uB7Holder_00296cc8 *holder);
u32 r5u_b7_0029c690(u32 value1, u8 *name, u32 value3, u32 value4);
u32 r5u_b7_0029d5c0(R5uB7OutSlot_0029d5c0 *out);
void r5u_b7_002a2664(R5uB7Stream_002a2664 *stream, R5uB7StrSlot_002a2664 *key);
void r5u_b7_002a2a4c(R5uB7Stream_002a2a4c *stream);
void r5u_b7_002a2e38(s8 is_signed, s32 format, R5uB7Cursor_002a2e38 *cursor_slot, R5uB7ArraySlot_002a2e38 *array_slot);
void r5u_b7_002a31cc(s8 reverse, R5uB7ObjSlot_002a31cc *object_slot, s32 count, R5uB7StrSlot_002a31cc *text);
void r5u_b7_002b530c(R5uB7Ctx_002b530c *ctx, R5uB7Arg_002b530c *arg, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);

#endif

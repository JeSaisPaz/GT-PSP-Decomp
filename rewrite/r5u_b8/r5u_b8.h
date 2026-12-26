/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 8 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B8_H
#define GT_R5U_B8_H
#include "../include/gt_types.h"

/* 0x002b3754: system language fallback. */
extern u32 r5u_data_00565524[];
extern char r5u_data_004b02d0[];
extern const char *r5u_callee_002b9974(void);
extern int r5u_callee_00331fd8(const char *left, const char *right);
extern int r5u_callee_002b95ec(s32 *values, s32 count);
extern u8 r5u_callee_00345858(u32 *slot, u32 value);
extern int sceUtilityGetSystemParamInt(u32 id, s32 *value);
extern int sceImposeSetLanguageMode(u32 language, u32 mode);

/* 0x002b5b04: merge 0x0057317c roster into 0x004fba14 list and sweep it. */
typedef struct R5uB8ListObj_0057317c R5uB8ListObj_0057317c;
typedef struct R5uB8TreeNode_0057317c R5uB8TreeNode_0057317c;
typedef struct R5uB8ListVt_0057317c R5uB8ListVt_0057317c;
typedef struct R5uB8Node_0057317c R5uB8Node_0057317c;
typedef struct R5uB8Entry_004fba14 R5uB8Entry_004fba14;
typedef u32 (*GtFn_R5uB8ListVt_0057317c_f_8)(R5uB8ListObj_0057317c *);
typedef void (*GtFn_R5uB8ListVt_0057317c_f_10)(R5uB8ListObj_0057317c *);
struct R5uB8ListVt_0057317c {
  u8 pad_0[8];
  GT_FNPTR32(GtFn_R5uB8ListVt_0057317c_f_8) f_8;
  u8 pad_c[4];
  GT_FNPTR32(GtFn_R5uB8ListVt_0057317c_f_10) f_10;
};
struct R5uB8TreeNode_0057317c {
  u32 f_0;
  GT_PTR32(R5uB8TreeNode_0057317c) f_4;
  GT_PTR32(R5uB8TreeNode_0057317c) f_8;
};
struct R5uB8ListObj_0057317c {
  GT_PTR32(R5uB8ListVt_0057317c) f_0;
  u8 pad_4[8];
  R5uB8TreeNode_0057317c f_c;
};
struct R5uB8Node_0057317c {
  GT_PTR32(R5uB8Node_0057317c) f_0;
  GT_PTR32(R5uB8ListObj_0057317c) f_4;
};
struct R5uB8Entry_004fba14 {
  GT_PTR32(R5uB8ListObj_0057317c) f_0;
  u32 f_4;
  GT_PTR32(R5uB8Entry_004fba14) f_8;
};
extern GT_PTR32(R5uB8Node_0057317c) r5u_ptr_0057317c;
extern GT_PTR32(R5uB8Entry_004fba14) r5u_ptr_004fba14;
extern u8 r5u_data_004fba10[];
extern void r5u_callee_0031bc10(void *root, void *position, R5uB8TreeNode_0057317c *node);
extern void r5u_callee_002b6264(void);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB8ListVt_0057317c, f_8) == 8, "R5uB8ListVt_0057317c.f_8");
_Static_assert(offsetof(R5uB8ListVt_0057317c, f_10) == 0x10, "R5uB8ListVt_0057317c.f_10");
_Static_assert(offsetof(R5uB8ListObj_0057317c, f_c) == 0xc, "R5uB8ListObj_0057317c.f_c");
_Static_assert(offsetof(R5uB8Node_0057317c, f_4) == 4, "R5uB8Node_0057317c.f_4");
_Static_assert(offsetof(R5uB8Entry_004fba14, f_8) == 8, "R5uB8Entry_004fba14.f_8");
#endif

/* 0x002b6c94: drain callback queue. */
typedef struct R5uB8JobObj_002b6c94 R5uB8JobObj_002b6c94;
typedef struct R5uB8JobVt_002b6c94 R5uB8JobVt_002b6c94;
typedef struct R5uB8Wrap_002b6c94 R5uB8Wrap_002b6c94;
typedef struct R5uB8Job_002b6c94 R5uB8Job_002b6c94;
typedef struct R5uB8Lock_002b6c94 R5uB8Lock_002b6c94;
typedef struct R5uB8Mgr_002b6c94 R5uB8Mgr_002b6c94;
typedef void (*GtFn_R5uB8JobVt_002b6c94_f_38)(R5uB8JobObj_002b6c94 *, R5uB8Wrap_002b6c94 *);
struct R5uB8JobVt_002b6c94 {
  u8 pad_0[0x38];
  GT_FNPTR32(GtFn_R5uB8JobVt_002b6c94_f_38) f_38;
};
struct R5uB8JobObj_002b6c94 {
  GT_PTR32(R5uB8JobVt_002b6c94) f_0;
};
struct R5uB8Wrap_002b6c94 {
  GT_PTR32(R5uB8JobObj_002b6c94) f_0;
};
typedef void (*GtFn_R5uB8Job_002b6c94_f_14)(u32);
struct R5uB8Job_002b6c94 {
  u8 pad_0[4];
  GT_PTR32(R5uB8Job_002b6c94) f_4;
  GT_PTR32(R5uB8Wrap_002b6c94) f_8;
  u8 pad_c[8];
  GT_FNPTR32(GtFn_R5uB8Job_002b6c94_f_14) f_14;
  u32 f_18;
};
struct R5uB8Lock_002b6c94 {
  u8 raw[0x30];
};
struct R5uB8Mgr_002b6c94 {
  u8 pad_0[0x14];
  R5uB8Lock_002b6c94 f_14;
  GT_PTR32(R5uB8Job_002b6c94) f_44;
  u32 f_48;
  u8 f_4c;
};
extern void r5u_callee_00324c44(void *lock);
extern void r5u_callee_00330888(void *lock);
extern void r5u_callee_00330b24(void *lock);
extern void r5u_callee_002b6914(void *object);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB8JobVt_002b6c94, f_38) == 0x38, "R5uB8JobVt_002b6c94.f_38");
_Static_assert(offsetof(R5uB8Job_002b6c94, f_8) == 8, "R5uB8Job_002b6c94.f_8");
_Static_assert(offsetof(R5uB8Job_002b6c94, f_14) == 0x14, "R5uB8Job_002b6c94.f_14");
_Static_assert(offsetof(R5uB8Job_002b6c94, f_18) == 0x18, "R5uB8Job_002b6c94.f_18");
_Static_assert(offsetof(R5uB8Mgr_002b6c94, f_44) == 0x44, "R5uB8Mgr_002b6c94.f_44");
_Static_assert(offsetof(R5uB8Mgr_002b6c94, f_4c) == 0x4c, "R5uB8Mgr_002b6c94.f_4c");
#endif

/* 0x002b6de0: create codec track object and fill result. */
typedef struct R5uB8CodecObj_002b6de0 R5uB8CodecObj_002b6de0;
typedef struct R5uB8CodecVt_002b6de0 R5uB8CodecVt_002b6de0;
typedef struct R5uB8TrackDesc_002b6de0 R5uB8TrackDesc_002b6de0;
typedef struct R5uB8Result_002b6de0 R5uB8Result_002b6de0;
typedef u32 (*GtFn_R5uB8CodecVt_002b6de0_f_28)(R5uB8CodecObj_002b6de0 *, const char *, u32, u32, float, float);
struct R5uB8CodecVt_002b6de0 {
  u8 pad_0[0x28];
  GT_FNPTR32(GtFn_R5uB8CodecVt_002b6de0_f_28) f_28;
};
struct R5uB8CodecObj_002b6de0 {
  GT_PTR32(R5uB8CodecVt_002b6de0) f_0;
};
struct R5uB8TrackDesc_002b6de0 {
  u8 pad_0[4];
  u32 f_4;
  u32 f_8;
  u32 f_c;
  u32 f_10;
};
struct R5uB8Result_002b6de0 {
  u32 f_0;
  u32 f_4;
  u32 f_8;
  GT_PTR32(R5uB8TrackDesc_002b6de0) f_c;
};
extern const char r5u_str_004b034c[];
extern const char r5u_str_004b0358[];
extern const char r5u_str_004b035c[];
extern const char r5u_str_004b0368[];
extern R5uB8Result_002b6de0 *r5u_callee_002b6d70(void);
extern R5uB8CodecObj_002b6de0 *r5u_callee_002b5ef0(const char *name);
extern u32 r5u_callee_002cf54c(void);
extern void r5u_callee_0033367c(void *buffer, u32 size, const char *format, ...);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB8CodecVt_002b6de0, f_28) == 0x28, "R5uB8CodecVt_002b6de0.f_28");
_Static_assert(offsetof(R5uB8TrackDesc_002b6de0, f_4) == 4, "R5uB8TrackDesc_002b6de0.f_4");
_Static_assert(offsetof(R5uB8TrackDesc_002b6de0, f_10) == 0x10, "R5uB8TrackDesc_002b6de0.f_10");
#endif

/* 0x002b944c: move queued callback pairs through a temporary ring. */
typedef struct R5uB8Queue_002b944c R5uB8Queue_002b944c;
typedef struct R5uB8LocalRing_002b944c R5uB8LocalRing_002b944c;
typedef struct R5uB8Manager_002b944c R5uB8Manager_002b944c;
typedef struct R5uB8Callback_002b944c R5uB8Callback_002b944c;
struct R5uB8Queue_002b944c {
  GT_PTR32(void) f_0;
  u32 f_4;
  u32 f_8;
  u32 f_c;
  GT_PTR32(u8) f_10;
  u32 f_14;
  u32 f_18;
};
struct R5uB8LocalRing_002b944c {
  R5uB8Queue_002b944c f_q;
  u8 f_storage[32];
};
struct R5uB8Manager_002b944c {
  u8 pad_0[0x20];
  R5uB8Queue_002b944c f_20;
  u8 f_3c[0x28];
};
typedef void (*GtFn_R5uB8Callback_002b944c_f_0)(u32);
struct R5uB8Callback_002b944c {
  GT_FNPTR32(GtFn_R5uB8Callback_002b944c_f_0) f_0;
  u32 f_4;
};
extern void r5u_callee_004384e0(R5uB8Queue_002b944c *queue, u8 *storage, u32 count);
extern void r5u_callee_00320a60(R5uB8Queue_002b944c *queue, s32 delta);
extern void r5u_callee_00320a8c(R5uB8Queue_002b944c *queue, s32 delta);
extern u32 r5u_callee_00438518(R5uB8Queue_002b944c *queue);
extern void r5u_callee_003304e0(void *lock);
extern void r5u_callee_00375a88(void *dst, const void *src, u32 size);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB8Queue_002b944c, f_4) == 4, "R5uB8Queue_002b944c.f_4");
_Static_assert(offsetof(R5uB8Queue_002b944c, f_8) == 8, "R5uB8Queue_002b944c.f_8");
_Static_assert(offsetof(R5uB8Queue_002b944c, f_c) == 0xc, "R5uB8Queue_002b944c.f_c");
_Static_assert(offsetof(R5uB8Queue_002b944c, f_10) == 0x10, "R5uB8Queue_002b944c.f_10");
_Static_assert(offsetof(R5uB8Queue_002b944c, f_14) == 0x14, "R5uB8Queue_002b944c.f_14");
_Static_assert(offsetof(R5uB8Queue_002b944c, f_18) == 0x18, "R5uB8Queue_002b944c.f_18");
_Static_assert(offsetof(R5uB8Manager_002b944c, f_20) == 0x20, "R5uB8Manager_002b944c.f_20");
_Static_assert(offsetof(R5uB8Manager_002b944c, f_3c) == 0x3c, "R5uB8Manager_002b944c.f_3c");
_Static_assert(sizeof(R5uB8Callback_002b944c) == 8, "R5uB8Callback_002b944c");
#endif

/* 0x002bb590: clear sixteen pools under lock. */
typedef struct R5uB8ElemVt_002bb590 R5uB8ElemVt_002bb590;
typedef struct R5uB8Elem_002bb590 R5uB8Elem_002bb590;
typedef struct R5uB8Pool_002bb590 R5uB8Pool_002bb590;
typedef struct R5uB8Lock_002bb590 R5uB8Lock_002bb590;
typedef struct R5uB8Mgr_002bb590 R5uB8Mgr_002bb590;
typedef void (*GtFn_R5uB8ElemVt_002bb590_f_0)(R5uB8Elem_002bb590 *);
struct R5uB8ElemVt_002bb590 {
  GT_FNPTR32(GtFn_R5uB8ElemVt_002bb590_f_0) f_0;
};
struct R5uB8Elem_002bb590 {
  GT_PTR32(R5uB8ElemVt_002bb590) f_0;
  u8 pad_4[0x1c];
};
struct R5uB8Pool_002bb590 {
  u32 f_0;
  s32 f_4;
  GT_PTR32(R5uB8Elem_002bb590) f_8;
  GT_PTR32(GT_PTR32(R5uB8Elem_002bb590)) f_c;
};
struct R5uB8Lock_002bb590 {
  u8 raw[0x28];
};
struct R5uB8Mgr_002bb590 {
  u8 pad_0[0x1c];
  R5uB8Pool_002bb590 f_1c[16];
  R5uB8Lock_002bb590 f_11c;
};
extern void r5u_callee_003304e0(void *lock);
extern u32 r5u_callee_0033057c(void *lock);
extern void r5u_callee_00360654(void *memory);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB8Elem_002bb590, f_0) == 0, "R5uB8Elem_002bb590.f_0");
_Static_assert(sizeof(R5uB8Elem_002bb590) == 0x20, "R5uB8Elem_002bb590");
_Static_assert(offsetof(R5uB8Pool_002bb590, f_8) == 8, "R5uB8Pool_002bb590.f_8");
_Static_assert(offsetof(R5uB8Pool_002bb590, f_c) == 12, "R5uB8Pool_002bb590.f_c");
_Static_assert(offsetof(R5uB8Mgr_002bb590, f_11c) == 0x11c, "R5uB8Mgr_002bb590.f_11c");
#endif

/* 0x002bd364/0x002bdfe0/0x002be0a4: base destructor for 0x004d2530 class. */
typedef struct R5uB8DestrElemVt_002bd364 R5uB8DestrElemVt_002bd364;
typedef struct R5uB8DestrElem_002bd364 R5uB8DestrElem_002bd364;
typedef struct R5uB8DestrSub_002bd364 R5uB8DestrSub_002bd364;
typedef struct R5uB8DestrObj_002bd364 R5uB8DestrObj_002bd364;
typedef void (*GtFn_R5uB8DestrElemVt_002bd364_f_0)(R5uB8DestrElem_002bd364 *);
struct R5uB8DestrElemVt_002bd364 {
  GT_FNPTR32(GtFn_R5uB8DestrElemVt_002bd364_f_0) f_0;
};
struct R5uB8DestrElem_002bd364 {
  GT_PTR32(R5uB8DestrElemVt_002bd364) f_0;
  u8 pad_4[0x28];
};
struct R5uB8DestrSub_002bd364 {
  u8 raw[0x34];
};
struct R5uB8DestrObj_002bd364 {
  GT_PTR32(void) f_0;
  R5uB8DestrSub_002bd364 f_4;
  GT_PTR32(R5uB8DestrElem_002bd364) f_38;
  u16 f_3c;
  u16 f_3e;
};
extern u8 r5u_data_004d2530[];
extern u8 r5u_data_004d2578[];
extern void r5u_callee_002be680(void *sub);
extern void r5u_callee_00360654(void *memory);
static __inline__ void r5u_b8_destroy_destructor_002bd364(R5uB8DestrObj_002bd364 *object)
{
  R5uB8DestrElem_002bd364 *base;
  R5uB8DestrElem_002bd364 *elem;
  GT_STORE_P(object->f_0 , r5u_data_004d2530);
  base = GT_LOAD_P(R5uB8DestrElem_002bd364, object->f_38);
  if (base != 0)
  {
    if ((object->f_3e & 1) == 0)
    {
      elem = base + ((s32 *)base)[-1];
      if (base != elem)
      {
        do
        {
          elem--;
          GT_LOAD_FN(GtFn_R5uB8DestrElemVt_002bd364_f_0, GT_LOAD_P(R5uB8DestrElemVt_002bd364, elem->f_0)->f_0)(elem);
        } while (elem != base);
      }
      r5u_callee_00360654((u8 *)base - 4);
    }
    GT_STORE_P(object->f_38 , 0);
  }
  object->f_3c = 0;
  r5u_callee_002be680(&object->f_4);
  GT_STORE_P(object->f_0 , r5u_data_004d2578);
}
#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R5uB8DestrElem_002bd364) == 0x2c, "R5uB8DestrElem_002bd364");
_Static_assert(offsetof(R5uB8DestrObj_002bd364, f_38) == 0x38, "R5uB8DestrObj_002bd364.f_38");
_Static_assert(offsetof(R5uB8DestrObj_002bd364, f_3c) == 0x3c, "R5uB8DestrObj_002bd364.f_3c");
_Static_assert(offsetof(R5uB8DestrObj_002bd364, f_3e) == 0x3e, "R5uB8DestrObj_002bd364.f_3e");
#endif

/* 0x002be23c/0x002be2ec: iterate table records into sink. */
typedef struct R5uB8Sink_002be23c R5uB8Sink_002be23c;
typedef struct R5uB8SinkVt_002be23c R5uB8SinkVt_002be23c;
typedef struct R5uB8Table_002be23c R5uB8Table_002be23c;
typedef struct R5uB8Record_002be23c R5uB8Record_002be23c;
typedef struct R5uB8Local_002be23c R5uB8Local_002be23c;
typedef struct R5uB8State_002be23c R5uB8State_002be23c;
typedef void (*GtFn_R5uB8SinkVt_002be23c_f_18)(R5uB8Sink_002be23c *, R5uB8Local_002be23c *);
struct R5uB8SinkVt_002be23c {
  u8 pad_0[0x18];
  GT_FNPTR32(GtFn_R5uB8SinkVt_002be23c_f_18) f_18;
};
struct R5uB8Sink_002be23c {
  GT_PTR32(R5uB8SinkVt_002be23c) f_0;
};
struct R5uB8Table_002be23c {
  u16 f_0;
  u16 f_2;
  u8 f_4[1];
};
struct R5uB8Record_002be23c {
  u8 f_0[6];
  u8 f_6;
};
struct R5uB8Local_002be23c {
  GT_PTR32(const void) f_0;
  u8 f_4[12];
};
struct R5uB8State_002be23c {
  u8 pad_0[8];
  GT_PTR32(R5uB8Sink_002be23c) f_8;
  GT_PTR32(R5uB8Table_002be23c) f_c;
  u8 pad_10[0x10];
  u32 f_20;
};
extern void r5u_callee_002be6a4(R5uB8Local_002be23c *local, const void *record);
extern void r5u_callee_002be6b4(R5uB8Local_002be23c *local);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB8SinkVt_002be23c, f_18) == 0x18, "R5uB8SinkVt_002be23c.f_18");
_Static_assert(offsetof(R5uB8Table_002be23c, f_2) == 2, "R5uB8Table_002be23c.f_2");
_Static_assert(offsetof(R5uB8Record_002be23c, f_6) == 6, "R5uB8Record_002be23c.f_6");
_Static_assert(sizeof(R5uB8Local_002be23c) == 16, "R5uB8Local_002be23c");
_Static_assert(offsetof(R5uB8State_002be23c, f_8) == 8, "R5uB8State_002be23c.f_8");
_Static_assert(offsetof(R5uB8State_002be23c, f_c) == 0xc, "R5uB8State_002be23c.f_c");
_Static_assert(offsetof(R5uB8State_002be23c, f_20) == 0x20, "R5uB8State_002be23c.f_20");
#endif

void r5u_b8_002b3754(void);
void r5u_b8_002b5b04(void);
void r5u_b8_002b6c94(R5uB8Mgr_002b6c94 *manager);
R5uB8Result_002b6de0 *r5u_b8_002b6de0(u32 value, R5uB8TrackDesc_002b6de0 *desc, u32 flag, float f1, float f2);
u32 r5u_b8_002b944c(R5uB8Manager_002b944c *manager);
u32 r5u_b8_002bb590(R5uB8Mgr_002bb590 *manager);
void r5u_b8_002bd364(R5uB8DestrObj_002bd364 *object);
void r5u_b8_002bdfe0(R5uB8DestrObj_002bd364 *object);
void r5u_b8_002be0a4(R5uB8DestrObj_002bd364 *object);
void r5u_b8_002be23c(R5uB8State_002be23c *state);
void r5u_b8_002be2ec(R5uB8State_002be23c *state, R5uB8Sink_002be23c *sink);

#endif

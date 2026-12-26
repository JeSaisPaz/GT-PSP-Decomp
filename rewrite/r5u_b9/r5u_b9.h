/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 9 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B9_H
#define GT_R5U_B9_H
#include "../include/gt_types.h"

/* 0x002be23c/0x002be2ec/0x002be324: table record iteration. */
typedef struct R5uB9Sink_002be23c R5uB9Sink_002be23c;
typedef struct R5uB9SinkVt_002be23c R5uB9SinkVt_002be23c;
typedef struct R5uB9Table_002be23c R5uB9Table_002be23c;
typedef struct R5uB9Record_002be23c R5uB9Record_002be23c;
typedef struct R5uB9Local_002be23c R5uB9Local_002be23c;
typedef struct R5uB9State_002be23c R5uB9State_002be23c;
typedef void (*GtFn_R5uB9SinkVt_002be23c_f_18)(R5uB9Sink_002be23c *, R5uB9Local_002be23c *);
typedef void (*GtFn_R5uB9SinkVt_002be23c_f_1c)(R5uB9Sink_002be23c *, R5uB9State_002be23c *, R5uB9Local_002be23c *);
struct R5uB9SinkVt_002be23c {
  u8 pad_0[0x18];
  GT_FNPTR32(GtFn_R5uB9SinkVt_002be23c_f_18) f_18;
  GT_FNPTR32(GtFn_R5uB9SinkVt_002be23c_f_1c) f_1c;
};
struct R5uB9Sink_002be23c {
  GT_PTR32(R5uB9SinkVt_002be23c) f_0;
};
struct R5uB9Table_002be23c {
  u16 f_0;
  u16 f_2;
  u16 f_4;
  u8 f_6;
  u8 pad_7[1];
};
struct __attribute__((packed)) R5uB9Record_002be23c {
  u32 f_0;
  u16 f_4;
  u8 f_6;
  u8 f_7;
};
struct R5uB9Local_002be23c {
  GT_PTR32(const void) f_0;
  u8 f_4[12];
};
struct R5uB9State_002be23c {
  u8 pad_0[8];
  GT_PTR32(R5uB9Sink_002be23c) f_8;
  GT_PTR32(R5uB9Table_002be23c) f_c;
  GT_PTR32(R5uB9Record_002be23c) f_10;
  GT_PTR32(R5uB9Local_002be23c) f_14;
  u8 pad_18[8];
  u32 f_20;
  s32 f_24;
  s32 f_28;
};
extern void r5u_callee_002be6a4(R5uB9Local_002be23c *local, const void *record);
extern void r5u_callee_002be6b4(R5uB9Local_002be23c *local);
extern u32 r5u_callee_002be230(R5uB9State_002be23c *state);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB9SinkVt_002be23c, f_18) == 0x18, "R5uB9SinkVt_002be23c.f_18");
_Static_assert(offsetof(R5uB9SinkVt_002be23c, f_1c) == 0x1c, "R5uB9SinkVt_002be23c.f_1c");
_Static_assert(offsetof(R5uB9Table_002be23c, f_4) == 4, "R5uB9Table_002be23c.f_4");
_Static_assert(offsetof(R5uB9Record_002be23c, f_4) == 4, "R5uB9Record_002be23c.f_4");
_Static_assert(offsetof(R5uB9Record_002be23c, f_6) == 6, "R5uB9Record_002be23c.f_6");
_Static_assert(sizeof(R5uB9Local_002be23c) == 16, "R5uB9Local_002be23c");
_Static_assert(offsetof(R5uB9State_002be23c, f_8) == 8, "R5uB9State_002be23c.f_8");
_Static_assert(offsetof(R5uB9State_002be23c, f_10) == 0x10, "R5uB9State_002be23c.f_10");
_Static_assert(offsetof(R5uB9State_002be23c, f_14) == 0x14, "R5uB9State_002be23c.f_14");
_Static_assert(offsetof(R5uB9State_002be23c, f_20) == 0x20, "R5uB9State_002be23c.f_20");
_Static_assert(offsetof(R5uB9State_002be23c, f_24) == 0x24, "R5uB9State_002be23c.f_24");
_Static_assert(offsetof(R5uB9State_002be23c, f_28) == 0x28, "R5uB9State_002be23c.f_28");
#endif

/* 0x002bad84/0x002baf54/0x002bb0d0/0x002bb410: pools and destructor helpers. */
typedef struct R5uB9Elem_002bad84 R5uB9Elem_002bad84;
typedef struct R5uB9ElemVt_002bad84 R5uB9ElemVt_002bad84;
typedef struct R5uB9Pool_002bad84 R5uB9Pool_002bad84;
typedef struct R5uB9Node_002bad84 R5uB9Node_002bad84;
typedef struct R5uB9List_002bad84 R5uB9List_002bad84;
typedef struct R5uB9Lock_002bad84 R5uB9Lock_002bad84;
typedef struct R5uB9Mgr_002bad84 R5uB9Mgr_002bad84;
typedef void (*GtFn_R5uB9ElemVt_002bad84_f_0)(R5uB9Elem_002bad84 *);
struct R5uB9ElemVt_002bad84 {
  GT_FNPTR32(GtFn_R5uB9ElemVt_002bad84_f_0) f_0;
};
struct R5uB9Elem_002bad84 {
  GT_PTR32(R5uB9ElemVt_002bad84) f_0;
  u8 pad_4[0x1c];
};
struct R5uB9Pool_002bad84 {
  u32 f_0;
  s32 f_4;
  GT_PTR32(R5uB9Elem_002bad84) f_8;
  GT_PTR32(GT_PTR32(void)) f_c;
};
struct R5uB9Node_002bad84 {
  u8 pad_0[4];
  u32 f_4;
  u8 pad_8[0x10];
  GT_PTR32(R5uB9Node_002bad84) f_18;
  GT_PTR32(R5uB9Node_002bad84) f_1c;
};
struct R5uB9List_002bad84 {
  u32 f_0;
  GT_PTR32(R5uB9Node_002bad84) f_4;
  u32 f_8;
  s32 f_c;
};
struct R5uB9Lock_002bad84 {
  u8 raw[0x28];
};
struct R5uB9Mgr_002bad84 {
  u8 pad_0[0x1c];
  R5uB9Pool_002bad84 f_1c[16];
  R5uB9Lock_002bad84 f_11c;
  R5uB9List_002bad84 f_144;
};
typedef struct R5uB9DestrObj_002baf54 R5uB9DestrObj_002baf54;
struct R5uB9DestrObj_002baf54 {
  GT_PTR32(void) f_0;
  u8 pad_4[0x18];
  R5uB9Pool_002bad84 f_1c[16];
  R5uB9Lock_002bad84 f_11c;
  GT_PTR32(void) f_144;
};
extern R5uB9Node_002bad84 *r5u_callee_002bb868(R5uB9List_002bad84 *list);
extern R5uB9Node_002bad84 *r5u_callee_002bb6f0(R5uB9List_002bad84 *list, R5uB9Node_002bad84 *node);
extern void r5u_callee_002bb7ec(R5uB9List_002bad84 *list, R5uB9Node_002bad84 *node);
extern void r5u_callee_003304e0(void *lock);
extern void r5u_callee_0033057c(void *lock);
extern void r5u_callee_00360654(void *memory);
extern void r5u_callee_002bb6c0(void *table);
extern int r5u_callee_00324dc4(void *mutex);
extern u8 r5u_data_004d2390[];
extern u8 r5u_data_004d23d8[];
static __inline__ void r5u_b9_clear_pool_002bad84(R5uB9Pool_002bad84 *pool)
{
  if (GT_LOAD_P(GT_PTR32(void), pool->f_c) != 0 && GT_LOAD_P(R5uB9Elem_002bad84, pool->f_8) != 0)
  {
    R5uB9Elem_002bad84 *base;
    R5uB9Elem_002bad84 *elem;
    base = GT_LOAD_P(R5uB9Elem_002bad84, pool->f_8);
    elem = base + ((s32 *)base)[-1];
    if (base != elem)
    {
      do
      {
        elem--;
        GT_LOAD_FN(GtFn_R5uB9ElemVt_002bad84_f_0, GT_LOAD_P(R5uB9ElemVt_002bad84, elem->f_0)->f_0)(elem);
      } while (elem != base);
    }
    r5u_callee_00360654((u8 *)base - 4);
    if (GT_LOAD_P(GT_PTR32(void), pool->f_c) == 0)
    {
      GT_STORE_P(pool->f_8 , 0);
    }
    else
    {
      r5u_callee_00360654(GT_LOAD_P(GT_PTR32(void), pool->f_c));
      GT_STORE_P(pool->f_8 , 0);
    }
    GT_STORE_P(pool->f_c , 0);
  }
}
#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R5uB9Elem_002bad84) == 0x20, "R5uB9Elem_002bad84");
_Static_assert(offsetof(R5uB9Pool_002bad84, f_8) == 8, "R5uB9Pool_002bad84.f_8");
_Static_assert(offsetof(R5uB9Pool_002bad84, f_c) == 12, "R5uB9Pool_002bad84.f_c");
_Static_assert(offsetof(R5uB9Node_002bad84, f_4) == 4, "R5uB9Node_002bad84.f_4");
_Static_assert(offsetof(R5uB9Node_002bad84, f_18) == 0x18, "R5uB9Node_002bad84.f_18");
_Static_assert(offsetof(R5uB9Node_002bad84, f_1c) == 0x1c, "R5uB9Node_002bad84.f_1c");
_Static_assert(offsetof(R5uB9List_002bad84, f_4) == 4, "R5uB9List_002bad84.f_4");
_Static_assert(offsetof(R5uB9List_002bad84, f_c) == 12, "R5uB9List_002bad84.f_c");
_Static_assert(offsetof(R5uB9Mgr_002bad84, f_11c) == 0x11c, "R5uB9Mgr_002bad84.f_11c");
_Static_assert(offsetof(R5uB9Mgr_002bad84, f_144) == 0x144, "R5uB9Mgr_002bad84.f_144");
_Static_assert(offsetof(R5uB9DestrObj_002baf54, f_11c) == 0x11c, "R5uB9DestrObj_002baf54.f_11c");
_Static_assert(offsetof(R5uB9DestrObj_002baf54, f_144) == 0x144, "R5uB9DestrObj_002baf54.f_144");
#endif

/* 0x002bc674/0x002bc764/0x002bcf08: worker creation and callback wiring. */
typedef struct R5uB9Worker R5uB9Worker;
typedef struct R5uB9WorkerVt_002bc674 R5uB9WorkerVt_002bc674;
typedef struct R5uB9Inner_002bc764 R5uB9Inner_002bc764;
typedef struct R5uB9Sub_002bc764 R5uB9Sub_002bc764;
typedef struct R5uB9StateVt_002bc764 R5uB9StateVt_002bc764;
typedef struct R5uB9State_002bc764 R5uB9State_002bc764;
typedef struct R5uB9Dims_002bc764 R5uB9Dims_002bc764;
typedef struct R5uB9Pair_002bcf08 R5uB9Pair_002bcf08;
typedef struct R5uB9Params_002bcf08 R5uB9Params_002bcf08;
typedef struct R5uB9Context_002bcf08 R5uB9Context_002bcf08;
typedef void (*GtFn_R5uB9WorkerVt_002bc674_f_4)(R5uB9Worker *);
typedef void (*GtFn_R5uB9WorkerVt_002bc674_f_8)(R5uB9Worker *);
struct R5uB9WorkerVt_002bc674 {
  u8 pad_0[4];
  GT_FNPTR32(GtFn_R5uB9WorkerVt_002bc674_f_4) f_4;
  GT_FNPTR32(GtFn_R5uB9WorkerVt_002bc674_f_8) f_8;
};
struct R5uB9Inner_002bc764 {
  u8 pad_0[0x14];
  u8 f_14;
};
typedef int (*GtFn_R5uB9Sub_002bc764_f_18)(void *, void *);
struct R5uB9Sub_002bc764 {
  GT_PTR32(void) f_0;
  u8 pad_4[0x10];
  u8 f_14;
  u8 pad_15[3];
  GT_FNPTR32(GtFn_R5uB9Sub_002bc764_f_18) f_18;
  u32 f_1c;
  u8 pad_20[8];
  u32 f_28;
  u32 f_2c;
  u8 f_30;
  u8 pad_31[7];
  u32 f_38;
  GT_PTR32(void) f_3c;
};
typedef void (*GtFn_R5uB9Worker_f_30)(void);
typedef void (*GtFn_R5uB9Worker_f_74)(u32, u32);
struct R5uB9Worker {
  GT_PTR32(R5uB9WorkerVt_002bc674) f_0;
  u8 pad_4[0x2c];
  GT_FNPTR32(GtFn_R5uB9Worker_f_30) f_30;
  u32 f_34;
  u8 pad_38[0x1c];
  GT_PTR32(R5uB9Inner_002bc764) f_54;
  u8 pad_58[0x10];
  u8 f_68;
  u8 pad_69[3];
  u32 f_6c;
  u32 f_70;
  GT_FNPTR32(GtFn_R5uB9Worker_f_74) f_74;
  u32 f_78;
  u32 f_7c;
  u8 pad_80[0x78];
  R5uB9Sub_002bc764 f_f8;
};
typedef void (*GtFn_R5uB9StateVt_002bc764_f_8)(R5uB9State_002bc764 *, u32);
typedef void (*GtFn_R5uB9StateVt_002bc764_f_c)(R5uB9State_002bc764 *, void *);
typedef u32 (*GtFn_R5uB9StateVt_002bc764_f_14)(R5uB9State_002bc764 *, void *, void *, void *, void *, void *);
struct R5uB9StateVt_002bc764 {
  u8 pad_0[8];
  GT_FNPTR32(GtFn_R5uB9StateVt_002bc764_f_8) f_8;
  GT_FNPTR32(GtFn_R5uB9StateVt_002bc764_f_c) f_c;
  u8 pad_10[4];
  GT_FNPTR32(GtFn_R5uB9StateVt_002bc764_f_14) f_14;
};
struct R5uB9State_002bc764 {
  GT_PTR32(R5uB9StateVt_002bc764) f_0;
  u32 f_4;
  GT_PTR32(R5uB9Worker) f_8;
  u8 f_c;
  u8 f_d;
  u8 f_e;
};
struct R5uB9Dims_002bc764 {
  u32 f_0;
  u32 f_4;
  u32 f_8;
  u32 f_c;
};
struct R5uB9Pair_002bcf08 {
  u32 f_0;
  u32 f_4;
};
typedef void (*GtFn_R5uB9Params_002bcf08_f_8)(u32, u32);
struct R5uB9Params_002bcf08 {
  u32 f_0;
  u32 f_4;
  GT_FNPTR32(GtFn_R5uB9Params_002bcf08_f_8) f_8;
  u32 f_c;
};
struct R5uB9Context_002bcf08 {
  u8 raw[0x140];
};
extern R5uB9WorkerVt_002bc674 r5u_data_004d24b8;
extern u8 r5u_data_004d24e8[];
extern void r5u_callee_002bc248(void);
extern int r5u_callee_002bc290(void *param1, void *param2);
extern void *r5u_callee_0035e344(u32 size);
extern void r5u_callee_0030a008(R5uB9Worker *worker);
extern void r5u_callee_00308dc8(R5uB9Sub_002bc764 *sub);
extern void *r5u_callee_0030aa48(void *first, void *key);
extern void r5u_callee_0030c29c(R5uB9Worker *worker);
extern void r5u_callee_00309e84(R5uB9Worker *worker, R5uB9Dims_002bc764 *dims);
extern void r5u_callee_0030a560(R5uB9Context_002bcf08 *context, R5uB9Worker *worker);
extern R5uB9Worker *r5u_callee_002bc674(void *key, u32 value1, void *context);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB9WorkerVt_002bc674, f_4) == 4, "R5uB9WorkerVt_002bc674.f_4");
_Static_assert(offsetof(R5uB9WorkerVt_002bc674, f_8) == 8, "R5uB9WorkerVt_002bc674.f_8");
_Static_assert(offsetof(R5uB9Inner_002bc764, f_14) == 0x14, "R5uB9Inner_002bc764.f_14");
_Static_assert(offsetof(R5uB9Sub_002bc764, f_14) == 0x14, "R5uB9Sub_002bc764.f_14");
_Static_assert(offsetof(R5uB9Sub_002bc764, f_18) == 0x18, "R5uB9Sub_002bc764.f_18");
_Static_assert(offsetof(R5uB9Sub_002bc764, f_28) == 0x28, "R5uB9Sub_002bc764.f_28");
_Static_assert(offsetof(R5uB9Sub_002bc764, f_30) == 0x30, "R5uB9Sub_002bc764.f_30");
_Static_assert(offsetof(R5uB9Sub_002bc764, f_38) == 0x38, "R5uB9Sub_002bc764.f_38");
_Static_assert(offsetof(R5uB9Worker, f_30) == 0x30, "R5uB9Worker.f_30");
_Static_assert(offsetof(R5uB9Worker, f_54) == 0x54, "R5uB9Worker.f_54");
_Static_assert(offsetof(R5uB9Worker, f_68) == 0x68, "R5uB9Worker.f_68");
_Static_assert(offsetof(R5uB9Worker, f_7c) == 0x7c, "R5uB9Worker.f_7c");
_Static_assert(offsetof(R5uB9Worker, f_f8) == 0xf8, "R5uB9Worker.f_f8");
_Static_assert(sizeof(R5uB9Worker) == 0x138, "R5uB9Worker");
_Static_assert(offsetof(R5uB9StateVt_002bc764, f_8) == 8, "R5uB9StateVt_002bc764.f_8");
_Static_assert(offsetof(R5uB9StateVt_002bc764, f_c) == 0xc, "R5uB9StateVt_002bc764.f_c");
_Static_assert(offsetof(R5uB9StateVt_002bc764, f_14) == 0x14, "R5uB9StateVt_002bc764.f_14");
_Static_assert(offsetof(R5uB9State_002bc764, f_8) == 8, "R5uB9State_002bc764.f_8");
_Static_assert(offsetof(R5uB9State_002bc764, f_c) == 0xc, "R5uB9State_002bc764.f_c");
_Static_assert(offsetof(R5uB9State_002bc764, f_e) == 0xe, "R5uB9State_002bc764.f_e");
#endif

/* 0x002c6e20: query file size and seek back to start. */
extern s64 sceIoLseek(s32 fd, s64 offset, s32 whence);

/* 0x002ca898: wait for MPEG ring buffer while flags allow playback. */
typedef struct R5uB9Mpeg_002ca898 R5uB9Mpeg_002ca898;
struct R5uB9Mpeg_002ca898 {
  u8 pad_0[0x164];
  u8 f_164[0x5c];
  u8 f_1c0[0x2c];
  u8 pad_1ec[0x118];
  u8 f_304;
  u8 f_305;
  u8 f_306;
};
extern u32 r5u_callee_002ca768(R5uB9Mpeg_002ca898 *mpeg);
extern void r5u_callee_002ca7a8(R5uB9Mpeg_002ca898 *mpeg);
extern s32 sceMpegRingbufferAvailableSize(void *ringbuffer);
extern void sceKernelDelayThread(u32 delay);
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R5uB9Mpeg_002ca898, f_164) == 0x164, "R5uB9Mpeg_002ca898.f_164");
_Static_assert(offsetof(R5uB9Mpeg_002ca898, f_1c0) == 0x1c0, "R5uB9Mpeg_002ca898.f_1c0");
_Static_assert(offsetof(R5uB9Mpeg_002ca898, f_304) == 0x304, "R5uB9Mpeg_002ca898.f_304");
_Static_assert(offsetof(R5uB9Mpeg_002ca898, f_306) == 0x306, "R5uB9Mpeg_002ca898.f_306");
#endif

void r5u_b9_002be23c(R5uB9State_002be23c *state);
void r5u_b9_002be324(R5uB9State_002be23c *state, s32 delta);
void r5u_b9_002bad84(R5uB9Mgr_002bad84 *manager);
R5uB9Worker *r5u_b9_002bc674(void *key, u32 value1, void *context);
void r5u_b9_002bc764(R5uB9State_002bc764 *state, u32 value, void *key, u8 flag, R5uB9Dims_002bc764 *dims, void *context);
void r5u_b9_002bcf08(R5uB9Context_002bcf08 *context, void *key, R5uB9Dims_002bc764 *dims, R5uB9Pair_002bcf08 *pair, R5uB9Params_002bcf08 *params, u8 flag);
void r5u_b9_002baf54(R5uB9DestrObj_002baf54 *object);
void r5u_b9_002bb0d0(R5uB9DestrObj_002baf54 *object);
void r5u_b9_002bb410(R5uB9DestrObj_002baf54 *object);
u32 r5u_b9_002c6e20(void *context, s32 fd, u32 *out);
u32 r5u_b9_002ca898(R5uB9Mpeg_002ca898 *mpeg);

#endif

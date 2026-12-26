/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 11 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B11_H
#define GT_R5U_B11_H
#include "../r5u_b10/r5u_b10.h"

extern u8 r5u_data_004d1368[];
extern u8 r5u_data_004d1e30[];
extern u8 r5u_data_004d1e58[];
extern u8 r5u_data_004d1e80[];
extern u8 r5u_data_004d2b38[];
extern u8 r5u_data_004f2ed8[];
extern u8 r5u_data_004fc120[];
extern u8 r5u_data_004fc138[];
extern const char r5u_str_004afc64[];
extern const char r5u_str_004afcf8[];
extern const char r5u_str_004afd04[];
extern const char r5u_str_004afcf4[];
extern const char r5u_str_004afd00[];
extern const char r5u_str_004b019c[];
extern const char r5u_str_004b0250[];
extern const char r5u_str_004b0274[];
extern const char r5u_str_004b02b0[];
extern const char r5u_str_004b02bc[];
extern const char r5u_str_004b02c0[];
extern const char r5u_str_004b02c4[];
extern const char r5u_str_004b0948[];
extern const char r5u_str_004b0950[];

extern void r5u_callee_00257ad8(void *dst_slot, void *value);
extern void r5u_callee_00257ab8(void *dst_slot, void *src_slot);
extern void *r5u_callee_00257c20(u32 size, u32 align);
extern void r5u_callee_00257828(void *object);
extern void r5u_callee_00381eb8(void *slot, const char *text, void *alloc_tmp);
extern void r5u_callee_0026b4d8(void *out_slot, void *source, void *sep_slot);
extern void r5u_callee_00268410(void *out_slot, void *element_slot);
extern void r5u_callee_00385054(void *dst_slot, void *src_slot);
extern void r5u_callee_002692d4(void *out_slot, void *text_slot);
extern void r5u_callee_0030ac60(u32 *out_values, u8 *text);
extern void r5u_callee_00294c1c(void *out_slot, u32 count);
extern void r5u_callee_00281b1c(void *out_slot, s32 value);
extern void r5u_callee_00331254(void *ptr);
extern void r5u_callee_00317fac(void *field);
extern void r5u_callee_002f70f8(void *field);
extern void r5u_callee_00324dc4(void *mutex);
extern void r5u_callee_002b8f2c(void *object);
extern void r5u_callee_00360654(void *object);

/* 0x002bfba8: scheduler loop with stream context object. */
typedef struct R5uB11Ctx_002bfba8 R5uB11Ctx_002bfba8;
typedef struct R5uB11Sched_002bfba8 R5uB11Sched_002bfba8;
struct R5uB11Ctx_002bfba8 {
  GT_PTR32(void) f_0;
  GT_PTR32(void) f_4;
  u8 f_8;
  u8 pad_9[3];
};
struct R5uB11Sched_002bfba8 {
  u8 pad_0[4];
  u8 f_4;
  u8 f_5;
  u8 pad_6[2];
  s32 f_8;
  float f_c;
  float f_10;
  u8 pad_14[0xc94];
  u8 f_ca8;
  u8 pad_ca9[7];
};
extern void r5u_callee_002beedc(R5uB11Ctx_002bfba8 *ctx);
extern void r5u_callee_002beeec(R5uB11Ctx_002bfba8 *ctx);
extern void r5u_callee_002bef5c(R5uB11Ctx_002bfba8 *ctx);
extern void r5u_callee_002bef90(R5uB11Ctx_002bfba8 *ctx, float fvalue);
extern void r5u_callee_002befb8(R5uB11Ctx_002bfba8 *ctx, float fvalue);
extern u8 r5u_callee_002befe0(R5uB11Ctx_002bfba8 *ctx);
extern s32 r5u_callee_00329e00(void);
extern void sceKernelDelayThread(u32 delay);
extern s32 r5u_callee_002bf91c(R5uB11Sched_002bfba8 *sched);
extern s32 r5u_callee_002bfa98(R5uB11Sched_002bfba8 *sched, char *buffer, u32 size);
extern u8 r5u_callee_002bf38c(R5uB11Ctx_002bfba8 *ctx, void *buffer, u32 flags, float f1, float f2);

/* 0x002b2ba0: encode six bytes from an object dump into an HArray. */
typedef struct R5uB11HVt_002b2ba0 R5uB11HVt_002b2ba0;
typedef struct R5uB11HObj_002b2ba0 R5uB11HObj_002b2ba0;
typedef struct R5uB11HObjSlot_002b2ba0 R5uB11HObjSlot_002b2ba0;
typedef struct R5uB11ValueSlot_002b2ba0 R5uB11ValueSlot_002b2ba0;
typedef struct R5uB11HArray_002b2ba0 R5uB11HArray_002b2ba0;
typedef void (*GtFn_R5uB11HVt_002b2ba0_f_c)(GT_PTR32(u8) *, R5uB11HObj_002b2ba0 *);
struct R5uB11HVt_002b2ba0 {
  u8 pad_0[0xc];
  GT_FNPTR32(GtFn_R5uB11HVt_002b2ba0_f_c) f_c;
};
struct R5uB11HObj_002b2ba0 { GT_PTR32(R5uB11HVt_002b2ba0) f_0; };
struct R5uB11HObjSlot_002b2ba0 { GT_PTR32(R5uB11HObj_002b2ba0) f_0; };
struct R5uB11ValueSlot_002b2ba0 { GT_PTR32(void) f_0; };
struct R5uB11HArray_002b2ba0 {
  u8 pad_0[0x14];
  GT_PTR32(GT_PTR32(void)) f_14;
};

/* 0x002af98c: join selected elements of a parsed JSON array. */
typedef struct R5uB11HVt_002af98c R5uB11HVt_002af98c;
typedef struct R5uB11HObj_002af98c R5uB11HObj_002af98c;
typedef struct R5uB11HArray_002af98c R5uB11HArray_002af98c;
typedef struct R5uB11ArraySlot_002af98c R5uB11ArraySlot_002af98c;
typedef struct R5uB11TextSource_002af98c R5uB11TextSource_002af98c;
typedef struct R5uB11Out_002af98c R5uB11Out_002af98c;
typedef void (*GtFn_R5uB11HVt_002af98c_f_c)(GT_PTR32(u8) *, R5uB11HObj_002af98c *);
typedef s32 (*GtFn_R5uB11HVt_002af98c_f_3c)(R5uB11HObj_002af98c *);
struct R5uB11HVt_002af98c {
  u8 pad_0[0xc];
  GT_FNPTR32(GtFn_R5uB11HVt_002af98c_f_c) f_c;
  u8 pad_10[0x2c];
  GT_FNPTR32(GtFn_R5uB11HVt_002af98c_f_3c) f_3c;
};
struct R5uB11HObj_002af98c { GT_PTR32(R5uB11HVt_002af98c) f_0; };
struct R5uB11HArray_002af98c {
  u8 pad_0[0x14];
  GT_PTR32(GT_PTR32(R5uB11HObj_002af98c)) f_14;
  GT_PTR32(GT_PTR32(R5uB11HObj_002af98c)) f_18;
  GT_PTR32(GT_PTR32(R5uB11HObj_002af98c)) f_1c;
};
struct R5uB11ArraySlot_002af98c { GT_PTR32(R5uB11HArray_002af98c) f_0; };
struct R5uB11TextSource_002af98c {
  u8 pad_0[0x14];
  GT_PTR32(char) f_14;
};
struct R5uB11Out_002af98c { GT_PTR32(R5uB11HObj_002af98c) f_0; };

/* 0x002b33cc: dump a declaration value to a text builder. */
typedef struct R5uB11DumpObj_002b33cc R5uB11DumpObj_002b33cc;
typedef struct R5uB11DumpVt_002b33cc R5uB11DumpVt_002b33cc;
typedef struct R5uB11Decl_002b33cc R5uB11Decl_002b33cc;
typedef struct R5uB11Builder_002b33cc R5uB11Builder_002b33cc;
typedef struct R5uB11PtrVec_002b33cc R5uB11PtrVec_002b33cc;
typedef void (*GtFn_R5uB11DumpVt_002b33cc_f_18)(R5uB11DumpObj_002b33cc *, R5uB11Builder_002b33cc *);
struct R5uB11DumpVt_002b33cc {
  u8 pad_0[0x18];
  GT_FNPTR32(GtFn_R5uB11DumpVt_002b33cc_f_18) f_18;
};
struct R5uB11DumpObj_002b33cc { GT_PTR32(R5uB11DumpVt_002b33cc) f_0; };
struct R5uB11Decl_002b33cc {
  u8 pad_0[0x10];
  u8 f_10;
  u8 pad_11[3];
  GT_PTR32(GT_PTR32(R5uB11DumpObj_002b33cc)) f_14;
  GT_PTR32(GT_PTR32(R5uB11DumpObj_002b33cc)) f_18;
  GT_PTR32(GT_PTR32(R5uB11DumpObj_002b33cc)) f_1c;
};
struct R5uB11Builder_002b33cc {
  s32 f_0;
  u8 f_4;
  u8 pad_5[3];
};
struct R5uB11PtrVec_002b33cc {
  GT_PTR32(GT_PTR32(void)) f_0;
  GT_PTR32(GT_PTR32(void)) f_4;
  GT_PTR32(GT_PTR32(void)) f_8;
};
extern void r5u_callee_002aa2d4(void *out_slot, void *value);
extern void r5u_callee_002aa224(void *out_slot, void *value);
extern void r5u_callee_002b30a4(void *object, void *vector);
extern void r5u_callee_002b3054(void *out_slot, void *object);
extern void r5u_callee_002b3004(void *out_slot, void *object);
extern void r5u_callee_002727ec(R5uB11Builder_002b33cc *builder, const char *format, ...);
extern void r5u_callee_002728cc(R5uB11Builder_002b33cc *builder);
extern void r5u_callee_002728e0(R5uB11Builder_002b33cc *builder);
extern void r5u_callee_00437acc(void *first, void *last, void *tmp);

/* 0x002c5cc8: ensure a play group exists and populate its entries. */
extern u64 r5u_callee_00318e38(const char *name);
extern const char *r5u_callee_002cf54c(void);
extern const char *r5u_callee_004160c4(void *value);
extern GT_PTR32(const char) *r5u_callee_00438edc(void *value);
extern R5uB10PlayGroup_002c5b54 *r5u_callee_002c5a68(const char *name);
extern s32 r5u_callee_002d1460(R5uB10PlayEntry_002c5b54 *entry, const char *text);
extern void r5u_callee_004390c8(R5uB10PlayVector_002c5b54 *vec, void *new_end, void *);
extern void r5u_callee_00439298(R5uB10PlayVector_002c5b54 *vec, void *pos, u32 count, void *value);
extern void r5u_callee_00333640(char *buffer, const char *format, ...);

/* 0x002a70b4: read a versioned byte-data map from a stream. */
typedef struct R5uB11Reader_002a70b4 R5uB11Reader_002a70b4;
typedef struct R5uB11ReaderNode_002a70b4 R5uB11ReaderNode_002a70b4;
typedef struct R5uB11Key_002a70b4 R5uB11Key_002a70b4;
typedef struct R5uB11Obj_002a70b4 R5uB11Obj_002a70b4;
typedef struct R5uB11Slot_002a70b4 R5uB11Slot_002a70b4;
struct R5uB11Reader_002a70b4 {
  GT_PTR32(void) f_0;
  u32 f_4;
  u32 f_8;
};
struct R5uB11ReaderNode_002a70b4 {
  u8 pad_0[0x10];
  GT_PTR32(u8) f_10;
  GT_PTR32(void) f_14;
};
struct R5uB11Key_002a70b4 {
  GT_PTR32(u8) f_0;
  u32 f_4;
};
struct R5uB11Slot_002a70b4 { GT_PTR32(void) f_0; };
struct R5uB11Obj_002a70b4 {
  u32 f_0;
  GT_PTR32(R5uB10Stream_002a6dc8) f_4;
  u8 f_map_a[0x18];
  u8 f_map_b[0x18];
  R5uB10Vector_002a6dc8 f_vec;
  u32 f_44;
};
extern u32 r5u_callee_0026dc1c(R5uB10Stream_002a6dc8 *stream);
extern void r5u_callee_002a5d84(void *object);
extern void r5u_callee_002a62c0(void *object);
extern u32 r5u_callee_0042d354(R5uB10Stream_002a6dc8 *stream);
extern void r5u_callee_002a5b68(void *object, void *slot);
extern void r5u_callee_002a57d4(void *object);
extern void r5u_callee_0042f360(void *out_slot, R5uB10Stream_002a6dc8 *stream);
extern R5uB11ReaderNode_002a70b4 *r5u_callee_0042d6c8(void *tree, void *key_slot);
extern R5uB11ReaderNode_002a70b4 *r5u_callee_0042dd6c(void *tree, void *key_slot);
extern R5uB11ReaderNode_002a70b4 *r5u_callee_0042f5fc(void *tree, R5uB11ReaderNode_002a70b4 *node, void *key);
extern int r5u_callee_00332170(const char *left, const char *right, u32 size);

/* 0x002cb5dc/0x002cbaf0/0x002cbcf8: large director destructor. */
typedef struct R5uB11DtorVt_002cb5dc R5uB11DtorVt_002cb5dc;
typedef struct R5uB11VtObj_002cb5dc R5uB11VtObj_002cb5dc;
typedef struct R5uB11RefVt_002cb5dc R5uB11RefVt_002cb5dc;
typedef struct R5uB11RefObj_002cb5dc R5uB11RefObj_002cb5dc;
typedef struct R5uB11DtorPair_002cb5dc R5uB11DtorPair_002cb5dc;
typedef struct R5uB11DtorNode_002cb5dc R5uB11DtorNode_002cb5dc;
typedef struct R5uB11DtorSlot_002cb5dc R5uB11DtorSlot_002cb5dc;
typedef struct R5uB11Dtor_002cb5dc R5uB11Dtor_002cb5dc;
typedef void (*GtFn_R5uB11DtorVt_002cb5dc_f_0)(R5uB11VtObj_002cb5dc *);
struct R5uB11DtorVt_002cb5dc {
  GT_FNPTR32(GtFn_R5uB11DtorVt_002cb5dc_f_0) f_0;
};
struct R5uB11VtObj_002cb5dc {
  GT_PTR32(R5uB11DtorVt_002cb5dc) f_0;
  u8 pad_4[0xd0];
};
typedef void (*GtFn_R5uB11RefVt_002cb5dc_f_8)(R5uB11RefObj_002cb5dc *);
typedef void (*GtFn_R5uB11RefVt_002cb5dc_f_c)(R5uB11RefObj_002cb5dc *);
struct R5uB11RefVt_002cb5dc {
  u8 pad_0[8];
  GT_FNPTR32(GtFn_R5uB11RefVt_002cb5dc_f_8) f_8;
  GT_FNPTR32(GtFn_R5uB11RefVt_002cb5dc_f_c) f_c;
};
struct R5uB11RefObj_002cb5dc {
  GT_PTR32(R5uB11RefVt_002cb5dc) f_0;
  s32 f_4;
  s32 f_8;
};
struct R5uB11DtorPair_002cb5dc {
  u32 f_0;
  GT_PTR32(R5uB11RefObj_002cb5dc) f_4;
};
struct R5uB11DtorNode_002cb5dc {
  R5uB11DtorPair_002cb5dc f_pairs[16];
  GT_PTR32(R5uB11DtorNode_002cb5dc) f_80;
  GT_PTR32(R5uB11DtorNode_002cb5dc) f_84;
};
struct R5uB11DtorSlot_002cb5dc {
  GT_PTR32(R5uB11DtorNode_002cb5dc) f_0;
  GT_PTR32(R5uB11DtorPair_002cb5dc) f_4;
  GT_PTR32(R5uB11DtorNode_002cb5dc) f_8;
  GT_PTR32(R5uB11DtorPair_002cb5dc) f_c;
  u32 f_10;
};
struct R5uB11Dtor_002cb5dc {
  GT_PTR32(u8) f_0;
  u8 pad_4[0x88];
  R5uB11DtorSlot_002cb5dc f_slot2;
  u8 pad_a0[4];
  R5uB11DtorSlot_002cb5dc f_slot1;
  u8 f_mutex[0x44];
  R5uB11VtObj_002cb5dc f_objs2[2];
  R5uB11VtObj_002cb5dc f_objs1[2];
  u8 f_44c[0xdc];
  u8 f_528[0xd0];
  u8 f_5f8[0x120];
};
static __inline__ void r5u_b11_dtor_slot_002cb5dc(R5uB11DtorSlot_002cb5dc *slot)
{
  R5uB11DtorPair_002cb5dc *cursor;
  R5uB11DtorNode_002cb5dc *node;
  R5uB11DtorNode_002cb5dc *child;
  R5uB11RefObj_002cb5dc *ref;
  s32 old_count;
  if ((void *)GT_LOAD_P(R5uB11DtorPair_002cb5dc, slot->f_c) != (void *)GT_LOAD_P(R5uB11DtorPair_002cb5dc, slot->f_4))
  {
    cursor = GT_LOAD_P(R5uB11DtorPair_002cb5dc, slot->f_c);
    for (;;)
    {
      if ((void *)cursor == (void *)GT_LOAD_P(R5uB11DtorNode_002cb5dc, slot->f_8))
      {
        node = GT_LOAD_P(R5uB11DtorNode_002cb5dc, GT_LOAD_P(R5uB11DtorNode_002cb5dc, slot->f_8)->f_80);
        cursor = &node->f_pairs[15];
        GT_STORE_P(slot->f_8 , node);
      }
      else
      {
        cursor = cursor - 1;
      }
      GT_STORE_P(slot->f_c , cursor);
      ref = GT_LOAD_P(R5uB11RefObj_002cb5dc, cursor->f_4);
      if (ref != 0)
      {
        old_count = ref->f_4;
        ref->f_4 = old_count - 1;
        if (old_count == 1)
        {
          GT_LOAD_FN(GtFn_R5uB11RefVt_002cb5dc_f_8, GT_LOAD_P(R5uB11RefVt_002cb5dc, ref->f_0)->f_8)(ref);
          old_count = ref->f_8;
          ref->f_8 = old_count - 1;
          if (old_count == 1)
          {
            GT_LOAD_FN(GtFn_R5uB11RefVt_002cb5dc_f_c, GT_LOAD_P(R5uB11RefVt_002cb5dc, ref->f_0)->f_c)(ref);
          }
        }
        cursor = GT_LOAD_P(R5uB11DtorPair_002cb5dc, slot->f_c);
      }
      if ((void *)cursor == (void *)GT_LOAD_P(R5uB11DtorPair_002cb5dc, slot->f_4))
      {
        break;
      }
      cursor = GT_LOAD_P(R5uB11DtorPair_002cb5dc, slot->f_c);
    }
  }
  node = GT_LOAD_P(R5uB11DtorNode_002cb5dc, slot->f_0);
  slot->f_10 = 0;
  if (node != 0)
  {
    child = GT_LOAD_P(R5uB11DtorNode_002cb5dc, node->f_80);
    while (child != 0)
    {
      R5uB11DtorNode_002cb5dc *next;
      next = GT_LOAD_P(R5uB11DtorNode_002cb5dc, child->f_80);
      r5u_callee_00331254(child);
      child = next;
    }
    while (node != 0)
    {
      R5uB11DtorNode_002cb5dc *next;
      next = GT_LOAD_P(R5uB11DtorNode_002cb5dc, node->f_84);
      r5u_callee_00331254(node);
      node = next;
    }
  }
}
static __inline__ void r5u_b11_dtor_body_002cb5dc(R5uB11Dtor_002cb5dc *object)
{
  GT_STORE_P(object->f_0 , r5u_data_004d2b38);
  r5u_callee_00317fac(object->f_5f8);
  r5u_callee_00317fac(object->f_528);
  r5u_callee_002f70f8(object->f_44c);
  GT_LOAD_FN(GtFn_R5uB11DtorVt_002cb5dc_f_0, GT_LOAD_P(R5uB11DtorVt_002cb5dc, object->f_objs1[1].f_0)->f_0)(&object->f_objs1[1]);
  GT_LOAD_FN(GtFn_R5uB11DtorVt_002cb5dc_f_0, GT_LOAD_P(R5uB11DtorVt_002cb5dc, object->f_objs1[0].f_0)->f_0)(&object->f_objs1[0]);
  GT_LOAD_FN(GtFn_R5uB11DtorVt_002cb5dc_f_0, GT_LOAD_P(R5uB11DtorVt_002cb5dc, object->f_objs2[1].f_0)->f_0)(&object->f_objs2[1]);
  GT_LOAD_FN(GtFn_R5uB11DtorVt_002cb5dc_f_0, GT_LOAD_P(R5uB11DtorVt_002cb5dc, object->f_objs2[0].f_0)->f_0)(&object->f_objs2[0]);
  r5u_callee_00324dc4(object->f_mutex);
  r5u_b11_dtor_slot_002cb5dc(&object->f_slot1);
  r5u_b11_dtor_slot_002cb5dc(&object->f_slot2);
  r5u_callee_002b8f2c(object);
}

/* 0x002c95d4: decode one video access unit into the ring buffer. */
typedef struct __attribute__((packed)) R5uB11ApSlot_002c95d4 R5uB11ApSlot_002c95d4;
typedef struct R5uB11Au_002c95d4 R5uB11Au_002c95d4;
typedef struct R5uB11Ring_002c95d4 R5uB11Ring_002c95d4;
typedef struct R5uB11AuState_002c95d4 R5uB11AuState_002c95d4;
typedef struct R5uB11Mpeg_002c95d4 R5uB11Mpeg_002c95d4;
typedef struct R5uB11Ctx_002c95d4 R5uB11Ctx_002c95d4;
struct __attribute__((packed)) R5uB11ApSlot_002c95d4 {
  GT_PTR32(u8) f_0;
  u32 f_4;
  u32 f_8;
  u32 f_c;
};
struct R5uB11Au_002c95d4 {
  u8 pad_0[4];
  s32 f_4;
  u8 pad_8[0x10];
};
struct R5uB11Ring_002c95d4 {
  u8 pad_0[4];
  s32 f_4;
  u8 pad_8[4];
  u32 f_c;
  GT_PTR32(u8) f_10;
  u32 f_14;
  u32 f_18;
};
struct R5uB11AuState_002c95d4 {
  u8 pad_0[0x164];
  u8 f_164[0x40];
};
struct R5uB11Mpeg_002c95d4 {
  u8 pad_0[0x84];
  u8 f_84[0x28];
  GT_PTR32(R5uB11Ring_002c95d4) f_ac;
  GT_PTR32(R5uB11AuState_002c95d4) f_b0;
  u32 f_b4;
  u8 pad_b8[4];
  GT_PTR32(R5uB11Au_002c95d4) f_bc;
  u32 f_c0;
  u8 pad_c4[0x10];
  u32 f_d4;
  u32 f_d8;
  GT_PTR32(void) f_dc;
  u8 pad_e0;
  u8 f_e1;
  u8 pad_e2[6];
  u8 f_e8;
};
struct R5uB11Ctx_002c95d4 {
  u8 pad_0[0x304];
  u8 f_304;
  u8 pad_305[0x213];
  u32 f_518;
};
extern void r5u_callee_003304e0(void *lock);
extern void r5u_callee_0033057c(void *lock);
extern void r5u_callee_00330b2c(void *object);
extern void r5u_callee_00320a8c(void *ring, u32 value);
extern void r5u_callee_00375a88(void *dst, const void *src, u32 size);
extern s32 r5u_callee_002c8d34(void *ctx, void *mpeg, void *source, s32 *out_values);
extern void r5u_callee_002c94a8(void *ctx, void *mpeg);
extern s32 sceMpegGetAvcAu(u32 mpeg, u32 stream, R5uB11Au_002c95d4 *au, u32 *out);

/* 0x002c9920: decode ATRAC/PCM audio packets into an audio ring. */
typedef struct R5uB11Au_002c9920 R5uB11Au_002c9920;
typedef struct R5uB11Ring2_002c9920 R5uB11Ring2_002c9920;
typedef struct R5uB11Audio_002c9920 R5uB11Audio_002c9920;
typedef struct R5uB11Ctx_002c9920 R5uB11Ctx_002c9920;
typedef struct R5uB11AudioPacket_002c9920 R5uB11AudioPacket_002c9920;
struct R5uB11Au_002c9920 {
  u8 pad_0[4];
  s32 f_4;
  u8 pad_8[8];
  GT_PTR32(u8) f_10;
  u32 f_14;
};
struct R5uB11Ring2_002c9920 {
  u8 pad_0[0x164];
  u8 f_164[0x40];
};
struct R5uB11Audio_002c9920 {
  u8 pad_0[0x80];
  u8 f_80[0x28];
  u32 f_a8;
  GT_PTR32(R5uB11Ring2_002c9920) f_ac;
  u32 f_b0;
  u8 pad_b4[4];
  GT_PTR32(R5uB11Au_002c9920) f_b8;
  u32 f_bc;
  u8 pad_c0[4];
  u32 f_c4;
  u8 pad_c8;
  u8 f_c9;
  u8 pad_ca[2];
  u32 f_cc;
  u8 pad_d0[4];
  u8 f_d4;
  u8 pad_d5[3];
};
struct R5uB11Ctx_002c9920 {
  u8 pad_0[0x304];
  u8 f_304;
};
struct R5uB11AudioPacket_002c9920 {
  u8 data[0x2000];
  u32 f_2000;
  u32 f_2004;
};
extern s32 r5u_callee_002c8d54(void *ctx, void *mpeg, u8 *buffer, u32 *flag);
extern s32 r5u_callee_00320580(u32 handle);
extern void r5u_callee_0032040c(u32 handle, void *buffer, u32 count);
extern void r5u_callee_002c986c(void *ctx, void *mpeg);
extern s32 sceMpegGetAtracAu(u32 mpeg, u32 stream, R5uB11Au_002c9920 *au, u32 *out);
extern s32 sceMpegGetPcmAu(u32 mpeg, u32 stream, R5uB11Au_002c9920 *au, u32 *out);

/* Function prototypes. */
void r5u_b11_002bfba8(R5uB11Sched_002bfba8 *sched);
void r5u_b11_002b2ba0(R5uB11ValueSlot_002b2ba0 *output, s32 count, R5uB11HObjSlot_002b2ba0 *object_slot);
R5uB11Out_002af98c *r5u_b11_002af98c(R5uB11Out_002af98c *out, R5uB11TextSource_002af98c *source, R5uB11ArraySlot_002af98c *target_slot);
void r5u_b11_002b33cc(R5uB11Decl_002b33cc *decl, R5uB11Builder_002b33cc *builder);
void *r5u_b11_002c5cc8(void *context, const char *name, u32 enabled_value);
void r5u_b11_002a70b4(R5uB11Obj_002a70b4 *object, R5uB11Slot_002a70b4 *slot);
void r5u_b11_002cb5dc(R5uB11Dtor_002cb5dc *object);
void r5u_b11_002cbaf0(R5uB11Dtor_002cb5dc *object);
void r5u_b11_002cbcf8(R5uB11Dtor_002cb5dc *object);
void r5u_b11_002c95d4(R5uB11Ctx_002c95d4 *ctx, R5uB11Mpeg_002c95d4 *mpeg);
void r5u_b11_002c9920(R5uB11Ctx_002c9920 *ctx, R5uB11Audio_002c9920 *mpeg);

#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R5uB11Ctx_002bfba8) == 12, "R5uB11Ctx_002bfba8");
_Static_assert(offsetof(R5uB11Sched_002bfba8, f_c) == 0xc, "R5uB11Sched_002bfba8.f_c");
_Static_assert(offsetof(R5uB11Sched_002bfba8, f_10) == 0x10, "R5uB11Sched_002bfba8.f_10");
_Static_assert(offsetof(R5uB11Sched_002bfba8, f_ca8) == 0xca8, "R5uB11Sched_002bfba8.f_ca8");
_Static_assert(sizeof(R5uB11Sched_002bfba8) == 0xcb0, "R5uB11Sched_002bfba8");
_Static_assert(offsetof(R5uB11HVt_002b2ba0, f_c) == 0xc, "R5uB11HVt_002b2ba0.f_c");
_Static_assert(offsetof(R5uB11HArray_002b2ba0, f_14) == 0x14, "R5uB11HArray_002b2ba0.f_14");
_Static_assert(offsetof(R5uB11HVt_002af98c, f_c) == 0xc, "R5uB11HVt_002af98c.f_c");
_Static_assert(offsetof(R5uB11HVt_002af98c, f_3c) == 0x3c, "R5uB11HVt_002af98c.f_3c");
_Static_assert(offsetof(R5uB11HArray_002af98c, f_14) == 0x14, "R5uB11HArray_002af98c.f_14");
_Static_assert(offsetof(R5uB11HArray_002af98c, f_18) == 0x18, "R5uB11HArray_002af98c.f_18");
_Static_assert(offsetof(R5uB11TextSource_002af98c, f_14) == 0x14, "R5uB11TextSource_002af98c.f_14");
_Static_assert(offsetof(R5uB11Decl_002b33cc, f_14) == 0x14, "R5uB11Decl_002b33cc.f_14");
_Static_assert(offsetof(R5uB11Decl_002b33cc, f_18) == 0x18, "R5uB11Decl_002b33cc.f_18");
_Static_assert(sizeof(R5uB11Builder_002b33cc) == 8, "R5uB11Builder_002b33cc");
_Static_assert(offsetof(R5uB11Obj_002a70b4, f_4) == 4, "R5uB11Obj_002a70b4.f_4");
_Static_assert(offsetof(R5uB11Obj_002a70b4, f_map_a) == 8, "R5uB11Obj_002a70b4.f_map_a");
_Static_assert(offsetof(R5uB11Obj_002a70b4, f_map_b) == 0x20, "R5uB11Obj_002a70b4.f_map_b");
_Static_assert(offsetof(R5uB11Obj_002a70b4, f_vec) == 0x38, "R5uB11Obj_002a70b4.f_vec");
_Static_assert(offsetof(R5uB11Obj_002a70b4, f_44) == 0x44, "R5uB11Obj_002a70b4.f_44");
_Static_assert(sizeof(R5uB11DtorSlot_002cb5dc) == 0x14, "R5uB11DtorSlot_002cb5dc");
_Static_assert(offsetof(R5uB11Dtor_002cb5dc, f_slot2) == 0x8c, "R5uB11Dtor_002cb5dc.f_slot2");
_Static_assert(offsetof(R5uB11Dtor_002cb5dc, f_slot1) == 0xa4, "R5uB11Dtor_002cb5dc.f_slot1");
_Static_assert(offsetof(R5uB11Dtor_002cb5dc, f_mutex) == 0xb8, "R5uB11Dtor_002cb5dc.f_mutex");
_Static_assert(offsetof(R5uB11Dtor_002cb5dc, f_objs2) == 0xfc, "R5uB11Dtor_002cb5dc.f_objs2");
_Static_assert(offsetof(R5uB11Dtor_002cb5dc, f_objs1) == 0x2a4, "R5uB11Dtor_002cb5dc.f_objs1");
_Static_assert(offsetof(R5uB11Dtor_002cb5dc, f_44c) == 0x44c, "R5uB11Dtor_002cb5dc.f_44c");
_Static_assert(offsetof(R5uB11Dtor_002cb5dc, f_528) == 0x528, "R5uB11Dtor_002cb5dc.f_528");
_Static_assert(offsetof(R5uB11Dtor_002cb5dc, f_5f8) == 0x5f8, "R5uB11Dtor_002cb5dc.f_5f8");
_Static_assert(sizeof(R5uB11ApSlot_002c95d4) == 0x10, "R5uB11ApSlot_002c95d4");
_Static_assert(offsetof(R5uB11Ring_002c95d4, f_10) == 0x10, "R5uB11Ring_002c95d4.f_10");
_Static_assert(offsetof(R5uB11Ring_002c95d4, f_14) == 0x14, "R5uB11Ring_002c95d4.f_14");
_Static_assert(offsetof(R5uB11Ring_002c95d4, f_18) == 0x18, "R5uB11Ring_002c95d4.f_18");
_Static_assert(offsetof(R5uB11Mpeg_002c95d4, f_84) == 0x84, "R5uB11Mpeg_002c95d4.f_84");
_Static_assert(offsetof(R5uB11Mpeg_002c95d4, f_ac) == 0xac, "R5uB11Mpeg_002c95d4.f_ac");
_Static_assert(offsetof(R5uB11Mpeg_002c95d4, f_b0) == 0xb0, "R5uB11Mpeg_002c95d4.f_b0");
_Static_assert(offsetof(R5uB11Mpeg_002c95d4, f_e8) == 0xe8, "R5uB11Mpeg_002c95d4.f_e8");
_Static_assert(offsetof(R5uB11Ctx_002c95d4, f_304) == 0x304, "R5uB11Ctx_002c95d4.f_304");
_Static_assert(offsetof(R5uB11Ctx_002c95d4, f_518) == 0x518, "R5uB11Ctx_002c95d4.f_518");
_Static_assert(offsetof(R5uB11Au_002c9920, f_10) == 0x10, "R5uB11Au_002c9920.f_10");
_Static_assert(offsetof(R5uB11Au_002c9920, f_14) == 0x14, "R5uB11Au_002c9920.f_14");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_80) == 0x80, "R5uB11Audio_002c9920.f_80");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_a8) == 0xa8, "R5uB11Audio_002c9920.f_a8");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_ac) == 0xac, "R5uB11Audio_002c9920.f_ac");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_b0) == 0xb0, "R5uB11Audio_002c9920.f_b0");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_b8) == 0xb8, "R5uB11Audio_002c9920.f_b8");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_bc) == 0xbc, "R5uB11Audio_002c9920.f_bc");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_c4) == 0xc4, "R5uB11Audio_002c9920.f_c4");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_cc) == 0xcc, "R5uB11Audio_002c9920.f_cc");
_Static_assert(offsetof(R5uB11Audio_002c9920, f_d4) == 0xd4, "R5uB11Audio_002c9920.f_d4");
_Static_assert(offsetof(R5uB11Ctx_002c9920, f_304) == 0x304, "R5uB11Ctx_002c9920.f_304");
_Static_assert(sizeof(R5uB11AudioPacket_002c9920) == 0x2008, "R5uB11AudioPacket_002c9920");
#endif

#endif

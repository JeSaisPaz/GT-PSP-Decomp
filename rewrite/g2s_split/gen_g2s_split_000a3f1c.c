/* GT PSP EBOOT 0x000a3f1c - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_000a3f1c(float fvalue, float value2_float, float value3_float, Arg3Object_282e98 *value4, s32 value5, s32 value6, u32 value7, u32 value8, u32 value9)
{
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  Frame_000a3f1c frame;
  LocalView_g2s_split_000a3f1c_fval *object_ptr;
  LocalView_g2s_split_000a3f1c_ptr *item_ptr;
  u64 result;
  if ((value4->s32_10c != value4->s32_108) || (GT_LOAD_P(LocalView_g2s_split_NestedView_000a3f1c_2, GT_LOAD_P(LocalView_g2s_split_NestedView_000a3f1c_1, value4->ptr_104)->ptr_0)->f32_c < fvalue))
  {
    frame.slot_e4 = FUN_003aa264(value6 + 0x50, value8);
    frame.slot_50 = frame.slot_e4;
    frame.slot_dc = FUN_003aa250(value6 + 0x38, &frame.slot_e4);
    item_ptr = (LocalView_g2s_split_000a3f1c_ptr *) ((__INTPTR_TYPE__) (((u64) frame.slot_dc) >> 0x20));
    frame.slot_50 = frame.slot_dc;
    FUN_003aa2b0(frame.slot_a4, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
    FUN_003aa2fc(frame.slot_d4, (u32) frame.slot_dc, frame.slot_a4);
    frame.slot_f4 = FUN_003aa264(value5 + 0x50, value7);
    frame.slot_50 = frame.slot_f4;
    frame.slot_ec = FUN_003aa250(value5 + 0x38, &frame.slot_f4);
    item_ptr = (LocalView_g2s_split_000a3f1c_ptr *) ((__INTPTR_TYPE__) (((u64) frame.slot_ec) >> 0x20));
    frame.slot_50 = frame.slot_ec;
    FUN_003aa2b0(frame.slot_a4, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
    FUN_003aa2fc(frame.slot_c8, (u32) frame.slot_ec, frame.slot_a4);
    FUN_003aa330(frame.slot_d4, frame.slot_c8);
    object_ptr = (void *) FUN_003a8230(value5);
    frame.slot_98 = GenNegF(object_ptr->f32_0);
    frame.slot_94 = GenNegF(object_ptr->f32_4);
    frame.slot_90 = GenNegF(object_ptr->f32_8);
    frame.slot_8c = object_ptr->f32_c;
    result = FUN_003aa278(&frame.slot_98, value7);
    frame.slot_50 = result;
    FUN_003a8284(frame.slot_bc, (s32) result, (s32) (((u64) result) >> 0x20));
    result = FUN_003aa278(&frame.slot_98, value9);
    frame.slot_50 = result;
    FUN_003a8284(frame.slot_b0, (s32) result, (s32) (((u64) result) >> 0x20));
    result = FUN_15ba_003aa278(&frame.slot_98, frame.slot_d4);
    frame.slot_50 = result;
    FUN_003a8284(frame.slot_d4, (s32) result, (s32) (((u64) result) >> 0x20));
    FUN_003aa294(frame.slot_88, frame.slot_bc);
    FUN_003aa294(frame.slot_78, frame.slot_d4);
    FUN_003aa294(frame.slot_68, frame.slot_b0);
    frame.slot_7c = fvalue;
    frame.slot_6c = value2;
    frame.slot_5c = value3;
    FUN_0015d08c(&value4->ptr_104, frame.slot_88);
  }
  return;
}

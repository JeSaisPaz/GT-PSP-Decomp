/* GT PSP EBOOT 0x000a3ce8 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_000a3ce8(float fvalue, float value2_float, float value3_float, Arg3Object_a1f13e *value4, s32 value5, u32 value6, u32 value7)
{
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  Frame_000a3ce8 frame;
  LocalView_g2s_split_000a3ce8_fval *object_ptr;
  LocalView_g2s_split_000a3ce8_ptr *item_ptr;
  if ((value4->s32_10c != value4->s32_108) || (GT_LOAD_P(LocalView_g2s_split_NestedView_000a3ce8_2, GT_LOAD_P(LocalView_g2s_split_NestedView_000a3ce8_1, value4->ptr_104)->ptr_0)->f32_c < fvalue))
  {
    frame.slot_d0 = FUN_003aa264(value5 + 0x50, value6);
    frame.slot_50 = frame.slot_d0;
    frame.slot_c8 = FUN_003aa250(value5 + 0x38, &frame.slot_d0);
    item_ptr = (LocalView_g2s_split_000a3ce8_ptr *) ((__INTPTR_TYPE__) (((u64) frame.slot_c8) >> 0x20));
    frame.slot_50 = frame.slot_c8;
    FUN_003aa2b0(frame.slot_9c, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
    FUN_003aa2fc(frame.slot_c0, (u32) frame.slot_c8, frame.slot_9c);
    object_ptr = (void *) FUN_003a8230(value5);
    frame.slot_90 = GenNegF(object_ptr->f32_0);
    frame.slot_8c = GenNegF(object_ptr->f32_4);
    frame.slot_88 = GenNegF(object_ptr->f32_8);
    frame.slot_84 = object_ptr->f32_c;
    frame.slot_d8 = FUN_003aa278(&frame.slot_90, value6);
    frame.slot_50 = frame.slot_d8;
    FUN_003a8284(frame.slot_b4, (s32) frame.slot_d8, (s32) (((u64) frame.slot_d8) >> 0x20));
    frame.slot_e0 = FUN_003aa278(&frame.slot_90, value7);
    frame.slot_50 = frame.slot_e0;
    FUN_003a8284(frame.slot_a8, (s32) frame.slot_e0, (s32) (((u64) frame.slot_e0) >> 0x20));
    frame.slot_e8 = FUN_15ba_003aa278(&frame.slot_90, frame.slot_c0);
    frame.slot_50 = frame.slot_e8;
    item_ptr = (void *) FUN_003aa28c(&frame.slot_e8);
    FUN_348b_003a8284(frame.slot_9c, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
    FUN_003aa364(frame.slot_c0, frame.slot_9c);
    FUN_003aa294(frame.slot_80, frame.slot_b4);
    FUN_003aa294(frame.slot_70, frame.slot_c0);
    FUN_003aa294(frame.slot_60, frame.slot_a8);
    frame.slot_74 = fvalue;
    frame.slot_64 = value2;
    frame.slot_54 = value3;
    FUN_0015d08c(&value4->ptr_104, frame.slot_80);
  }
  return;
}

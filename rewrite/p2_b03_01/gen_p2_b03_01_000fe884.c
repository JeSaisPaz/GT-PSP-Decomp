/* GT PSP EBOOT 0x000fe884 - leaf helper */
#include "p2_b03_01.h"
Arg0Object_c76783 *gen_p2_b03_01_000fe884(Arg0Object_c76783 *object, Arg1Object_7604a9 *value2, Arg2Object_0e669a *object3)
{
  Frame_000fe884 frame;
  s32 offset;
  s32 delta;
  LocalView_p2_b03_01_000fe884_ptr *object_ptr;
  LocalView_p2_b03_01_000fe884_ptr *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  value_f = FUN_f465_000fd03c(object3->f32_4, value2);
  offset = FUN_000fcf94(value_f, value2);
  object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2_b03_01_000fe884_ptr, value2->ptr_58)) + (offset * 0x28));
  delta = 0;
  if ((offset + 1) != value2->s32_54)
  {
    delta = (offset + 1) * 0x28;
  }
  factor_f = GenBitsF32((u32) object_ptr->u32_24);
  item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2_b03_01_000fe884_ptr, value2->ptr_58)) + delta);
  scale_f = (float) FUN_9376_000fd0a0(value_f, factor_f, value2, 0);
  ratio_f = (float) FUN_fba6_000fd0a0(gt_fpu_from_bits(item_ptr->u32_24), factor_f, value2, 0);
  frame.slot_80 = object_ptr->u32_14;
  frame.slot_84 = object_ptr->u32_10;
  frame.slot_88 = object_ptr->u32_c;
  frame.slot_9c = item_ptr->u32_10;
  frame.slot_98 = item_ptr->u32_14;
  frame.slot_a0 = item_ptr->u32_c;
  frame.slot_94 = frame.slot_a0;
  frame.slot_90 = frame.slot_9c;
  frame.slot_8c = frame.slot_98;
  FUN_b23f_00346a68(&frame.slot_a0, &frame.slot_a0, &frame.slot_88);
  frame.slot_b0 = frame.slot_98;
  frame.slot_8c = frame.slot_98;
  frame.slot_b8 = frame.slot_a0;
  frame.slot_b4 = frame.slot_9c;
  frame.slot_94 = frame.slot_a0;
  frame.slot_90 = frame.slot_9c;
  FUN_c667_003465e8(GenDivF(scale_f, ratio_f), &frame.slot_b8);
  frame.slot_ac = frame.slot_b8;
  frame.slot_a8 = frame.slot_b4;
  frame.slot_a4 = frame.slot_b0;
  FUN_b23f_00346a34(&frame.slot_ac, &frame.slot_ac, &frame.slot_88);
  frame.slot_94 = frame.slot_ac;
  frame.slot_90 = frame.slot_a8;
  frame.slot_8c = frame.slot_a4;
  if (0.0f <= object3->f32_0)
  {
    frame.slot_88 = object_ptr->u32_18;
    frame.slot_84 = object_ptr->u32_1c;
    frame.slot_80 = object_ptr->u32_20;
    frame.slot_bc = item_ptr->u32_20;
    frame.slot_c4 = item_ptr->u32_18;
    frame.slot_c0 = (float) item_ptr->f32_1c;
  }
  else
  {
    frame.slot_88 = object_ptr->u32_0;
    frame.slot_84 = object_ptr->u32_4;
    frame.slot_80 = object_ptr->u32_8;
    frame.slot_bc = item_ptr->u32_8;
    frame.slot_c4 = item_ptr->u32_0;
    frame.slot_c0 = (float) item_ptr->f32_4;
  }
  FUN_b23f_00346a68(&frame.slot_c4, &frame.slot_c4, &frame.slot_88);
  frame.slot_d8 = frame.slot_c0;
  frame.slot_dc = frame.slot_c4;
  frame.slot_d4 = frame.slot_bc;
  FUN_c667_003465e8(GenDivF(scale_f, ratio_f), &frame.slot_dc);
  frame.slot_d0 = frame.slot_dc;
  frame.slot_cc = frame.slot_d8;
  frame.slot_c8 = frame.slot_d4;
  FUN_b23f_00346a34(&frame.slot_d0, &frame.slot_d0, &frame.slot_88);
  frame.slot_e8 = frame.slot_d0;
  frame.slot_e4 = frame.slot_cc;
  frame.slot_e0 = frame.slot_c8;
  FUN_b23f_00346a68(&frame.slot_e8, &frame.slot_e8, &frame.slot_94);
  frame.slot_7c = frame.slot_e8;
  frame.slot_78 = frame.slot_e4;
  frame.slot_74 = frame.slot_e0;
  weight_f = (float) FUN_888e_00346720(&frame.slot_7c);
  FUN_c667_003465e8(GenDivF(1.0f, GenSqrtF(weight_f)), &frame.slot_7c);
  frame.slot_f4 = frame.slot_7c;
  frame.slot_f0 = frame.slot_78;
  frame.slot_ec = frame.slot_74;
  FUN_c667_003465e8(GenAbsF(object3->f32_0), &frame.slot_f4);
  object->f32_0 = GenBitsF32((u32) frame.slot_f4);
  object->f32_4 = frame.slot_f0;
  object->f32_8 = GenBitsF32((u32) frame.slot_ec);
  frame.slot_100 = frame.slot_f4;
  frame.slot_fc = frame.slot_f0;
  frame.slot_f8 = frame.slot_ec;
  FUN_b23f_00346a34(&frame.slot_100, &frame.slot_100, &frame.slot_94);
  object->f32_8 = GenBitsF32((u32) frame.slot_f8);
  object->f32_0 = GenBitsF32((u32) frame.slot_100);
  object->f32_4 = GenAddF(frame.slot_fc, 3.0f);
  frame.slot_3c = 0xffffffff;
  frame.slot_40 = 0;
  delta = FUN_6016_000fe554(value2, frame.slot_70, object);
  if (delta != 0)
  {
    object->f32_4 = GenBitsF32((u32) frame.slot_6c);
  }
  return object;
}

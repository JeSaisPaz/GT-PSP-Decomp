/* GT PSP EBOOT 0x001dc2c4 - leaf helper */
#include "b07_proj_r2_02.h"
void *gen_b07_proj_r2_02_001dc2c4(Arg0Object_5f8ac1 *value, Arg1Object_eb8b87 *object2, Arg2Object_9496b0 *value3, u32 value4)
{
  Frame_001dc2c4 frame;
  u8 word;
  volatile s32 spin;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  /* two short integer delay loops in v0 (counts 0 and 1); no observable effect */
  spin = 0;
  do
  {
    word = spin != (-1);
    spin = spin - 1;
  }
  while (word);
  spin = 1;
  do
  {
    word = spin != 0;
    spin = spin - 1;
  }
  while (word);
  ratio_f = value3->f32_18;
  factor_f = value3->f32_1c;
  scale_f = FUN_001a4b68(object2);
  frame.slot_44 = FUN_001a4b80(object2);
  frame.slot_40 = GenMulF(ratio_f, value->f32_1e8);
  frame.slot_34 = GenMulF(factor_f, value->f32_1fc);
  frame.slot_38 = GenMulF(ratio_f, value->f32_1f8);
  frame.slot_3c = GenMulF(factor_f, value->f32_1ec);
  frame.slot_50 = 0;
  frame.slot_4c = 0;
  frame.slot_48 = scale_f;
  GT_LOAD_FN(Vcall_001dc2c4_1, GT_LOAD_P(Vtable_001dc2c4_object2, object2->ptr_0)->ptr_110)(object2, value4);
  object2->u8_118 = 1;
  object2->s8_150 = (s8) ((value->u32_1b0 & 0xff) >> 7);
  object2->u8_151 = ((u8) (((u32) value->u32_1b0) >> 8)) & 1;
  object2->s8_152 = (s8) ((value->u32_1b0 & 0x3ff) >> 9);
  FUN_001601c4(((void *) object2) + 0x160, ((void *) value) + 0x1c0);
  object2->f32_170 = value->f32_1e0;
  value_f = value->f32_1e4;
  GT_STORE_P(object2->ptr_11c , value3);
  object2->f32_174 = value_f;
  FUN_001a532c(object2, &frame.slot_50, &frame.slot_40);
  FUN_001a4c24(object2);
  return GT_LOAD_FN(Vcall_001dc2c4_2, GT_LOAD_P(Vtable_001dc2c4_object2, object2->ptr_0)->ptr_114)(object2);
}

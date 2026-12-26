/* GT PSP EBOOT 0x002f7fec - leaf helper */
#include "p2r5_b11_01.h"
u32 p2r5_p2r5_b11_01_002f7fec(void *value, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6)
{
  Frame_002f7fec frame;
  LocalView_p2r5_b11_01_002f7fec_fval *object_ptr;
  s32 state;
  u32 word;
  LocalView_p2r5_b11_01_002f7fec_fval *item_ptr;
  LocalView_p2r5_b11_01_002f7fec_fval *node_ptr;
  LocalView_p2r5_b11_01_002f7fec_fval *record_ptr;
  LocalView_p2r5_b11_01_002f7fec_fval *owner_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  item_ptr = (value3 * 0xc) + value;
  object_ptr = value + (value2 * 0xc);
  owner_ptr = value + (value6 * 0xc);
  record_ptr = value + (value4 * 0xc);
  node_ptr = value + (value5 * 0xc);
  frame.slot_40 = object_ptr->f32_8;
  frame.slot_48 = object_ptr->f32_0;
  frame.slot_44 = object_ptr->f32_4;
  frame.slot_34 = GenSubF(owner_ptr->f32_8, frame.slot_40);
  frame.slot_3c = GenSubF(owner_ptr->f32_0, frame.slot_48);
  frame.slot_38 = GenSubF(owner_ptr->f32_4, frame.slot_44);
  frame.slot_60 = GenSubF(item_ptr->f32_0, frame.slot_48);
  frame.slot_5c = GenSubF(item_ptr->f32_4, frame.slot_44);
  frame.slot_58 = GenSubF(item_ptr->f32_8, frame.slot_40);
  frame.slot_54 = GenSubF(record_ptr->f32_0, frame.slot_48);
  frame.slot_50 = GenSubF(record_ptr->f32_4, frame.slot_44);
  frame.slot_4c = GenSubF(record_ptr->f32_8, frame.slot_40);
  frame.slot_48 = GenSubF(node_ptr->f32_0, frame.slot_48);
  frame.slot_44 = GenSubF(node_ptr->f32_4, frame.slot_44);
  frame.slot_40 = GenSubF(node_ptr->f32_8, frame.slot_40);
  value_f = (float) FUN_002f7f8c(&frame.slot_60, &frame.slot_54, &frame.slot_3c);
  scale_f = (float) FUN_002f7f8c(&frame.slot_54, &frame.slot_48, &frame.slot_3c);
  ratio_f = (float) FUN_002f7f8c(&frame.slot_48, &frame.slot_60, &frame.slot_3c);
  if ((gen_u8_00543308 == '\0') && ((state = FUN_8ad3_0036041c(gen_arrs8_00543308), state != 0)))
  {
    gen_fdata_00543310 = GenMulF(GenSqrtF(GenAddF(GenAddF(GenMulF(value_f, value_f), GenMulF(scale_f, scale_f)), GenMulF(ratio_f, ratio_f))), -0.0001f);
    FUN_00360494(gen_arru8_00543308);
  }
  factor_f = GenNegF(gen_fdata_00543310);
  if ((((factor_f < value_f) || (factor_f < scale_f)) || ((word = 1, factor_f < ratio_f))) && (((word = 0, (gen_fdata_00543310 <= value_f) && (gen_fdata_00543310 <= scale_f))) && ((word = 1, ratio_f < gen_fdata_00543310))))
  {
    word = 0;
  }
  return word;
}

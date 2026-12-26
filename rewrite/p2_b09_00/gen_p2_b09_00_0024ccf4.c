/* GT PSP EBOOT 0x0024ccf4 - leaf helper */
#include "p2_b09_00.h"
#include "../include/gt_fpu.h"
void gen_p2_b09_00_0024ccf4(float value_float, float value2_float, float value3_float, float value4_float, float value5_float, float value6_float, float value7_float, float value8_float, Arg8Object_427df8 *value9)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  u32 value4 = gt_fpu_bits(value4_float);
  u32 value5 = gt_fpu_bits(value5_float);
  u32 value6 = gt_fpu_bits(value6_float);
  u32 value7 = gt_fpu_bits(value7_float);
  u32 value8 = gt_fpu_bits(value8_float);
  u8 *gen_ptr_004f28e8_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_004f28e8);
  Frame_0024ccf4 frame;
  float value_f;
  float scale_f;
  float ratio_f;
  LocalView_p2_b09_00_0024ccf4_fval4 *object_ptr;
  LocalView_p2_b09_00_0024ccf4_fval4 *item_ptr;
  float *aux_ptr;
  LocalView_p2_b09_00_0024ccf4_tmp *node_ptr;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (gen_ptr_004f28e8_bytes + 0x6c)));
  if (node_ptr == 0)
  {
    factor_f = *((float *) (gen_ptr_004f28e8_bytes + 0x4c));
    weight_f = *((float *) (gen_ptr_004f28e8_bytes + 0x48));
    delta_f = value9->f32_80;
    time_f = value9->f32_7c;
    object_ptr = (void *) gen_arrfloat_004db758;
    item_ptr = (void *) frame.slot_40;
    do
    {
      value_f = object_ptr->f32_4;
      scale_f = object_ptr->f32_8;
      ratio_f = object_ptr->f32_c;
      item_ptr->f32_0 = object_ptr->f32_0;
      object_ptr = ((void *) object_ptr) + 0x10;
      aux_ptr = ((void *) item_ptr) + 0x10;
      item_ptr->f32_4 = value_f;
      item_ptr->f32_8 = scale_f;
      item_ptr->f32_c = ratio_f;
      item_ptr = (void *) aux_ptr;
    }
    while (((void *) object_ptr) != gen_arrfloat_004db778);
    *aux_ptr = gt_fpu_from_bits(gen_data_004db778);
    frame.slot_80 = value5;
    frame.slot_7c = value6;
    frame.slot_78 = value7;
    frame.slot_74 = value8;
    frame.slot_60 = value;
    frame.slot_5c = value2;
    frame.slot_58 = value3;
    frame.slot_54 = value4;
    frame.slot_40[0] = time_f;
    frame.slot_40[4] = delta_f;
    frame.slot_40[6] = GenMulF(weight_f, time_f);
    frame.slot_40[7] = GenMulF(factor_f, delta_f);
    FUN_00355838();
    FUN_0034fd2c(6, frame.slot_40, 2, &frame.slot_60, &frame.slot_80);
  }
  else
  {
    frame.slot_80 = value;
    frame.slot_7c = value2;
    frame.slot_78 = value3;
    frame.slot_60 = value5;
    frame.slot_5c = value6;
    frame.slot_58 = value7;
    if ((1.1920929e-07f <= GenAbsF(node_ptr->f32_4)) || (1.1920929e-07f <= GenAbsF(node_ptr->f32_c)))
    {
      frame.slot_74 = value2;
      frame.slot_70 = value;
      frame.slot_6c = value4;
      frame.slot_68 = value3;
      frame.slot_64 = value4;
      frame.slot_54 = value6;
      frame.slot_50 = value5;
      frame.slot_4c = value8;
      frame.slot_48 = value7;
      frame.slot_44 = value8;
      FUN_00355838();
      FUN_0034fd2c(4, node_ptr, 4, &frame.slot_80, &frame.slot_60);
    }
    else
    {
      frame.slot_74 = value4;
      frame.slot_54 = value8;
      FUN_00355838();
      FUN_0034fd2c(6, node_ptr, 2, &frame.slot_80, &frame.slot_60);
    }
  }
  return;
}

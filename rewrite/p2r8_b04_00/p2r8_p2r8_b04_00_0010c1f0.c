/* GT PSP EBOOT 0x0010c1f0 - leaf helper */
#include "p2r8_b04_00.h"
void p2r8_p2r8_b04_00_0010c1f0(void *value, u32 *object2, s32 value3)
{
  Frame_0010c1f0 frame;
  float *aux_ptr;
  u8 word;
  u8 offset;
  LocalView_p2r8_b04_00_0010c1f0_ptr *object_ptr;
  s32 delta;
  u8 data_word;
  u8 *temp_ptr;
  s32 distance;
  u8 *call_ptr;
  u32 stride;
  u32 amount;
  LocalView_p2r8_b04_00_0010c1f0_ptr4 *item_ptr;
  s32 adjustment;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  if (0 < value3)
  {
    weight_f = 0.0f;
    frame.slot_90 = GenBitsF32((u32) 0);
    frame.slot_8c = GenBitsF32((u32) 0);
    frame.slot_88 = GenBitsF32((u32) 0);
    GT_STORE_P(frame.slot_5c , (void *) object2);
    object_ptr = FUN_002b4940(value, 0);
    frame.slot_a0[1] = (float) object_ptr->f32_0;
    frame.slot_a0[2] = (float) object_ptr->f32_4;
    frame.slot_a0[3] = (float) object_ptr->f32_8;
    value_f = (float) FUN_002b4990(value, 0, 0);
    delta = FUN_002b4718(value);
    if (1 < delta)
    {
      object_ptr = FUN_002b4940(value, 1);
      frame.slot_90 = object_ptr->f32_0;
      frame.slot_8c = object_ptr->f32_4;
      frame.slot_88 = object_ptr->f32_8;
      weight_f = (float) FUN_002b4990(value, 1, 0);
    }
    frame.slot_60 = value3 * 8;
    delta = (s32) ((u8 *) __builtin_alloca((frame.slot_60 + 0x26U) & 0xfffffff0) - (u8 *) frame.slot_a0);
    item_ptr = (LocalView_p2r8_b04_00_0010c1f0_ptr4 *) (((u8 *) frame.slot_a0) + delta);
    adjustment = 0;
    factor_f = 1.0f;
    stride = 0;
    amount = 0;
    object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_0010c1f0_ptr, frame.slot_5c);
    do
    {
      frame.slot_84 = object_ptr->f32_0;
      frame.slot_80 = object_ptr->f32_4;
      frame.slot_7c = object_ptr->f32_8;
      adjustment = adjustment + 1;
      frame.slot_a0[0] = 0.0f;
      FUN_b23f_00346a68(frame.slot_78, &frame.slot_84, &frame.slot_90);
      FUN_6769_00346a68(&frame.slot_84, &frame.slot_84, (float *) (((u8 *) frame.slot_a0) + 4));
      scale_f = (float) FUN_888e_00346720(&frame.slot_84);
      scale_f = GenSqrtF(scale_f);
      if (scale_f < factor_f)
      {
        scale_f = 1.0f;
      }
      ratio_f = (float) FUN_888e_00346720(frame.slot_78);
      ratio_f = GenSqrtF(ratio_f);
      offset = (stride + 1) < stride;
      if (ratio_f < factor_f)
      {
        ratio_f = 1.0f;
      }
      aux_ptr = ((void *) object_ptr) + 0xc;
      object_ptr = ((void *) object_ptr) + 0x14;
      scale_f = GenAddF(GenDivF(value_f, scale_f), GenDivF(weight_f, ratio_f));
      scale_f = GenMulF(scale_f, GenMulF(scale_f, *aux_ptr));
      frame.slot_a0[0] = scale_f;
      item_ptr->u32_0 = stride;
      item_ptr->u32_4 = amount | (gt_fpu_bits(scale_f));
      item_ptr = ((void *) item_ptr) + 8;
      stride = stride + 1;
      amount = offset + amount;
    }
    while (value3 != adjustment);
    call_ptr = (((u8 *) frame.slot_a0) + frame.slot_60) + delta;
    if ((((u8 *) frame.slot_a0) + delta) != call_ptr)
    {
      adjustment = ((call_ptr - ((u8 *) frame.slot_a0)) - delta) >> 3;
      distance = 0;
      if (adjustment != 1)
      {
        do
        {
          adjustment = adjustment >> 1;
          distance = distance + 1;
        }
        while (adjustment != 1);
        distance = distance * 2;
      }
      FUN_003d7b44(((u8 *) frame.slot_a0) + delta, call_ptr, distance);
      FUN_003d7970(((u8 *) frame.slot_a0) + delta, call_ptr);
    }
    temp_ptr = (((u8 *) frame.slot_a0) + ((value3 + (-1)) * 8)) + delta;
    call_ptr = (void *) gen_arru8_004865f4;
    delta = 0;
    do
    {
      word = *temp_ptr;
      offset = delta < 4;
      temp_ptr = temp_ptr + (-8);
      *((s8 *) ((((u8 *) GT_LOAD_P(LocalView_p2r8_b04_00_0010c1f0_ptr, frame.slot_5c)) + ((((u32) word) * 5) * 4)) + 16)) = (s8) delta;
      data_word = 3;
      delta = delta + 1;
      if (offset)
      {
        data_word = *call_ptr;
      }
      *((((u8 *) GT_LOAD_P(LocalView_p2r8_b04_00_0010c1f0_ptr, frame.slot_5c)) + (((u32) word) * 0x14)) + 0x11) = data_word;
      call_ptr = call_ptr + 1;
    }
    while (value3 != delta);
  }
  return;
}

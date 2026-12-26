/* GT PSP EBOOT 0x0011a2a8 - leaf helper */
#include "b04_course_02.h"
Arg1Object_9496b0 *gen_b04_course_02_0011a2a8(float fvalue, Arg1Object_9496b0 *value2, Arg2Object_514a6e *value3, Arg3Object_ef3e32 *object4)
{
  Frame_0011a2a8 frame;
  s32 offset;
  float *aux_ptr;
  float *temp_ptr;
  s32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  time_f = object4->f32_3c;
  delta_f = object4->f32_38;
  factor_f = object4->f32_18;
  weight_f = object4->f32_1c;
  frame.slot_40[0] = object4->f32_0;
  frame.slot_40[1] = object4->f32_4;
  frame.slot_40[2] = object4->f32_8;
  frame.slot_40[3] = object4->f32_c;
  frame.slot_40[4] = object4->f32_10;
  frame.slot_40[5] = object4->f32_14;
  frame.slot_20[0] = object4->f32_20;
  frame.slot_20[1] = object4->f32_24;
  frame.slot_20[2] = object4->f32_28;
  frame.slot_20[3] = object4->f32_2c;
  frame.slot_20[4] = object4->f32_30;
  frame.slot_20[5] = object4->f32_34;
  if (object4->f32_40 == 1.4013e-45f)
  {
    if (GenSubF(1.0f, fvalue) < 0.5f)
    {
      value_f = GenSubF(value3->f32_238, 4.0f);
      value3->f32_238 = value_f;
    }
    else
    {
      value_f = GenAddF(value3->f32_238, 4.0f);
      value3->f32_238 = value_f;
    }
    value_f = GenAddF(value3->f32_234, value_f);
    value3->f32_234 = value_f;
    if (value_f < 0.0f)
    {
      value_f = 0.0f;
      value3->f32_234 = GenBitsF32((u32) 0);
    }
    if (1.0f < value_f)
    {
      value_f = 1.0f;
      value3->f32_234 = GenBitsF32((u32) 0x3f800000);
    }
    delta = 0;
    value3->f32_234 = value_f;
    while (1)
    {
      offset = delta * 4;
      aux_ptr = (float *) (((u8 *) frame.slot_40) + (delta * 4));
      temp_ptr = (float *) (((u8 *) frame.slot_20) + (delta * 4));
      ratio_f = frame.slot_40[delta + 3];
      scale_f = frame.slot_20[delta + 3];
      delta = delta + 1;
      *((float *) (((void *) value2) + offset)) = GenAddF(*aux_ptr, GenMulF(GenSubF(*temp_ptr, *aux_ptr), value_f));
      *((float *) (((u8 *) (((void *) value2) + 0xc)) + offset)) = GenAddF(ratio_f, GenMulF(GenSubF(scale_f, ratio_f), value3->f32_234));
      if (delta == 3)
        break;
      value_f = value3->f32_234;
    }

  }
  else
  {
    if (object4->f32_40 != 2.8026e-45f)
    {
      delta = 0;
      do
      {
        offset = delta * 4;
        aux_ptr = (float *) (((u8 *) frame.slot_40) + (delta * 4));
        temp_ptr = (float *) (((u8 *) frame.slot_20) + (delta * 4));
        scale_f = frame.slot_40[delta + 3];
        value_f = frame.slot_20[delta + 3];
        delta = delta + 1;
        *((float *) (((void *) value2) + offset)) = GenAddF(*aux_ptr, GenMulF(fvalue, GenSubF(*temp_ptr, *aux_ptr)));
        *((float *) (((u8 *) (((void *) value2) + 0xc)) + offset)) = GenAddF(scale_f, GenMulF(fvalue, GenSubF(value_f, scale_f)));
      }
      while (delta != 3);
      value2->f32_18 = GenAddF(factor_f, GenMulF(fvalue, GenSubF(delta_f, factor_f)));
      value2->f32_1c = GenAddF(weight_f, GenMulF(fvalue, GenSubF(time_f, weight_f)));
      return value2;
    }
    delta = 0;
    value3->f32_234 = GenDivF(GenMulF(fvalue, 130.0f), GenSubF(GenAddF(GenMulF(fvalue, 60.0f), 100.0f), 30.0f));
    do
    {
      offset = delta * 4;
      aux_ptr = (float *) (((u8 *) frame.slot_40) + (delta * 4));
      temp_ptr = (float *) (((u8 *) frame.slot_20) + (delta * 4));
      scale_f = frame.slot_40[delta + 3];
      value_f = frame.slot_20[delta + 3];
      delta = delta + 1;
      *((float *) (((void *) value2) + offset)) = GenAddF(*aux_ptr, GenMulF(GenSubF(*temp_ptr, *aux_ptr), value3->f32_234));
      *((float *) (((u8 *) (((void *) value2) + 0xc)) + offset)) = GenAddF(scale_f, GenMulF(GenSubF(value_f, scale_f), value3->f32_234));
    }
    while (delta != 3);
  }
  value2->f32_18 = GenAddF(factor_f, GenMulF(GenSubF(delta_f, factor_f), value3->f32_234));
  value2->f32_1c = GenAddF(weight_f, GenMulF(GenSubF(time_f, weight_f), value3->f32_234));
  return value2;
}

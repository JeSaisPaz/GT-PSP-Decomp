/* GT PSP EBOOT 0x001001c8 - leaf helper */
#include "p2r9g_b04_00.h"
#include "../include/gt_fpu.h"
u32 p2r9g_p2r9g_b04_00_001001c8(Arg0Object_85960d *value, void *value2, Arg2Object_d0ad12 *object3, Arg3Object_c76783 *object4, Arg3Object_c76783 *object5, s32 value6, u32 value7, u32 value8)
{
  Frame_001001c8 frame;
  u8 word;
  u32 result;
  s32 state;
  u32 index;
  LocalView_p2r9g_b04_00_001001c8_fval *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  if (((s32) value7) < 0)
  {
    result = FUN_000ffb30(value, value2, object4, object5, value8);
  }
  else
  {
    word = *(((u8 *) GT_LOAD_P(void, value->voidptr_80)) + value6);
    index = (u32) (word >> 6);
    object_ptr = ((void *) object3) + (index * 4);
    value_f = GenMulF(GenAddF((float) (word & 0x3f), 0.5f), 0.015625f);
    ratio_f = GenBitsF32((u32) ((u32 *) object4)[index]);
    weight_f = GenAddF(GenMulF(object_ptr->f32_0, GenSubF(1.0f, value_f)), GenMulF(value_f, object_ptr->f32_c));
    factor_f = GenSubF(ratio_f, weight_f);
    value_f = GenSubF(gt_fpu_from_bits(((u32 *) object5)[index]), weight_f);
    value8 = value8 * 2;
    if (GenMulF(factor_f, value_f) < 0.0f)
    {
      scale_f = GenDivF(1.0f, GenSubF(gt_fpu_from_bits(((u32 *) object5)[index]), ratio_f));
      frame.slot_58[2] = (float) object3->f32_14;
      frame.slot_70[3] = (float) object3->f32_0;
      frame.slot_70[4] = (float) object3->f32_4;
      frame.slot_70[5] = (float) object3->f32_8;
      frame.slot_58[0] = (float) object3->f32_c;
      frame.slot_58[1] = (float) object3->f32_10;
      ratio_f = GenMulF(scale_f, GenSubF(weight_f, ratio_f));
      value_f = GenMulF(value_f, scale_f);
      frame.slot_70[2] = GenAddF(GenMulF(value_f, object4->f32_8), GenMulF(ratio_f, object5->f32_8));
      frame.slot_70[0] = GenAddF(GenMulF(value_f, object4->f32_0), GenMulF(ratio_f, object5->f32_0));
      frame.slot_70[1] = GenAddF(GenMulF(value_f, object4->f32_4), GenMulF(ratio_f, object5->f32_4));
      frame.slot_70[index] = weight_f;
      if (factor_f < 0.0f)
      {
        ((float *) (void *) &frame)[index + 6] = weight_f;
        state = p2r9g_p2r9g_b04_00_001001c8(value, value2, (void *) (((u8 *) frame.slot_70) + 12), object4, (void *) frame.slot_70, value6 + 1, value7 - 1, value8);
        result = 1;
        if (state == 0)
        {
          ((float *) (void *) &frame)[index + 6] = object_ptr->f32_c;
          frame.slot_70[index + 3] = weight_f;
          state = p2r9g_p2r9g_b04_00_001001c8(value, value2, (void *) (((u8 *) frame.slot_70) + 12), (void *) frame.slot_70, object5, value6 + (1 << (value7 & 0x1f)), value7 - 1, value8 + 1);
          if (state == 0)
          {
            result = 0;
          }
          else
          {
            result = 1;
          }
        }
      }
      else
      {
        frame.slot_70[index + 3] = weight_f;
        state = p2r9g_p2r9g_b04_00_001001c8(value, value2, (void *) (((u8 *) frame.slot_70) + 12), object4, (void *) frame.slot_70, value6 + (1 << (value7 & 0x1f)), value7 - 1, value8 + 1);
        result = 1;
        if (state == 0)
        {
          value_f = object_ptr->f32_0;
          ((float *) (void *) &frame)[index + 6] = weight_f;
          frame.slot_70[index + 3] = value_f;
          state = p2r9g_p2r9g_b04_00_001001c8(value, value2, (void *) (((u8 *) frame.slot_70) + 12), (void *) frame.slot_70, object5, value6 + 1, value7 - 1, value8);
          if (state == 0)
          {
            result = 0;
          }
          else
          {
            result = 1;
          }
        }
      }
    }
    else
    {
      frame.slot_58[2] = (float) object3->f32_14;
      if (factor_f < 0.0f)
      {
        frame.slot_70[3] = (float) object3->f32_0;
        frame.slot_70[4] = (float) object3->f32_4;
        frame.slot_70[5] = (float) object3->f32_8;
        frame.slot_58[0] = (float) object3->f32_c;
        frame.slot_58[1] = (float) object3->f32_10;
        ((float *) (void *) &frame)[index + 6] = weight_f;
        state = p2r9g_p2r9g_b04_00_001001c8(value, value2, (void *) (((u8 *) frame.slot_70) + 12), object4, object5, value6 + 1, value7 - 1, value8);
        if (state == 0)
        {
          result = 0;
        }
        else
        {
          result = 1;
        }
      }
      else
      {
        frame.slot_70[3] = (float) object3->f32_0;
        frame.slot_70[4] = (float) object3->f32_4;
        frame.slot_70[5] = (float) object3->f32_8;
        frame.slot_58[0] = (float) object3->f32_c;
        frame.slot_58[1] = (float) object3->f32_10;
        frame.slot_70[index + 3] = weight_f;
        state = p2r9g_p2r9g_b04_00_001001c8(value, value2, (void *) (((u8 *) frame.slot_70) + 12), object4, object5, value6 + (1 << (value7 & 0x1f)), value7 - 1, value8 + 1);
        result = 1;
        if (state == 0)
        {
          result = 0;
        }
      }
    }
  }
  return result;
}

/* GT PSP EBOOT 0x001fdc8c - leaf helper */
#include "b07_proj_04.h"
#include "../include/gt_div.h"
void gen_b07_proj_04_001fdc8c(float fvalue, float fvalue2, Arg2Object_143cbc *value3, u32 value4_word, s32 value5)
{
  u8 value4 = (u8) value4_word;
  Frame_001fdc8c frame;
  s32 offset;
  LocalView_b07_proj_04_001fdc8c_tmp2 *object_ptr;
  s32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  s32 distance;
  frame.slot_60 = 0.0f;
  frame.slot_5c = 0.0f;
  offset = FUN_001fd014(value3, &frame.slot_60, &frame.slot_5c);
  if (value4 == '\0')
  {
    distance = gt_sdiv((offset + value5) + (-1), value5);
    offset = value5;
  }
  else
  {
    offset = gt_sdiv((offset + value5) + (-1), value5);
    distance = value5;
  }
  frame.slot_58 = GenAddF(GenAddF(GenAddF(fvalue, fvalue), GenMulF(gt_fpu_cvt_s_w(distance), frame.slot_60)), GenMulF((float) (distance + (-1)), fvalue2));
  frame.slot_54 = GenAddF(GenAddF(GenAddF(fvalue, fvalue), GenMulF(gt_fpu_cvt_s_w(offset), frame.slot_5c)), GenMulF(fvalue2, (float) (offset + (-1))));
  FUN_b940_001669c4(value3, 0, 0, &frame.slot_58, &frame.slot_54);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fdc8c_tmp2, value3->ptr_f4);
  value_f = GenAddF(fvalue, GenMulF(frame.slot_60, 0.5f));
  scale_f = GenAddF(fvalue, GenMulF(frame.slot_5c, 0.5f));
  if (object_ptr != 0)
  {
    ratio_f = 0.5f;
    delta = 0;
    do
    {
      if ((object_ptr->u32_e0 & 0x1000) == 0)
      {
        FUN_b940_0016635c(object_ptr, 0, 0, &frame.slot_58, &frame.slot_54);
        frame.slot_50 = GenAddF(scale_f, GenMulF(frame.slot_54, -0.5f));
        frame.slot_4c[0] = GenAddF(value_f, GenMulF(frame.slot_58, -0.5f));
        FUN_00cf_001669c4(object_ptr, frame.slot_4c, &frame.slot_50, 0, 0);
        if (value4 == '\0')
        {
          delta = delta + 1;
          scale_f = GenAddF(scale_f, GenAddF(fvalue2, frame.slot_5c));
          if (offset <= delta)
          {
            scale_f = GenAddF(fvalue, GenMulF(frame.slot_5c, ratio_f));
            delta = 0;
            value_f = GenAddF(value_f, GenAddF(fvalue2, frame.slot_60));
          }
        }
        else
        {
          delta = delta + 1;
          value_f = GenAddF(value_f, GenAddF(fvalue2, frame.slot_60));
          if (distance <= delta)
          {
            value_f = GenAddF(fvalue, GenMulF(frame.slot_60, ratio_f));
            delta = 0;
            scale_f = GenAddF(scale_f, GenAddF(fvalue2, frame.slot_5c));
          }
        }
      }
      object_ptr = FUN_00164a38(object_ptr);
    }
    while (object_ptr != 0);
  }
  return;
}

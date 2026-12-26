/* GT PSP EBOOT 0x00167324 - leaf helper */
#include "b05_ui_r2_00.h"
#include "../include/gt_fpu.h"
void gen_b05_ui_r2_00_00167324(Arg0Object_9a835c *value, Arg1Object_c8b5c8 *object2)
{
  Frame_00167324 frame;
  float value_f;
  if (GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0) != 0)
  {
    FUN_b940_0016635c(value, 0, 0, &frame.slot_20, frame.slot_1c);
    if (0.0f < frame.slot_20)
    {
      value_f = object2->f32_8;
      GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0)->u32_0 = gt_fpu_bits(GenDivF(object2->f32_0, frame.slot_20));
      GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0)->f32_8 = GenDivF(value_f, frame.slot_20);
    }
    else
    {
      GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0)->u32_0 = 0.0f;
      GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0)->f32_8 = GenBitsF32((u32) 0x3f800000);
    }
    if (0.0f < frame.slot_1c[0])
    {
      value_f = object2->f32_c;
      GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0)->f32_4 = GenDivF(object2->f32_4, frame.slot_1c[0]);
      GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0)->f32_c = GenDivF(value_f, frame.slot_1c[0]);
    }
    else
    {
      GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0)->f32_4 = GenBitsF32((u32) 0);
      GT_LOAD_P(Arg1Object_c8b5c8, value->ptr_d0)->f32_c = GenBitsF32((u32) 0x3f800000);
    }
  }
  return;
}

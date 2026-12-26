/* GT PSP EBOOT 0x0034bc34 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0034bc34(float fvalue, Arg2Object_dcc0bc *object2, Arg2Object_dcc0bc *object3, Arg2Object_dcc0bc *object4)
{
  Frame_0034bc34 frame;
  float value_f;
  float scale_f;
  float ratio_f;
  if (fvalue == 0.0f)
  {
    ratio_f = object3->f32_0;
  }
  else
  {
    ratio_f = 1.0f;
    if (fvalue == 1.0f)
    {
      object2->f32_0 = object4->f32_0;
      object2->f32_4 = object4->f32_4;
      object2->f32_8 = object4->f32_8;
      object2->f32_c = object4->f32_c;
      return;
    }
    value_f = (float) FUN_003467ec(object3, object4);
    if (value_f < 0.0f)
    {
      frame.slot_40 = GenNegF(object4->f32_0);
      frame.slot_3c = GenNegF(object4->f32_4);
      frame.slot_38 = GenNegF(object4->f32_8);
      frame.slot_34 = GenNegF(object4->f32_c);
      gen_p2_b13_00_0034bc34(fvalue, object2, object3, (void *) (&frame.slot_40));
      return;
    }
    if (ratio_f < value_f)
    {
      FUN_0034bbbc(object2, object3, object4, fvalue);
      return;
    }
    value_f = (float) FUN_00345f3c(value_f);
    scale_f = (float) FUN_00345cc8(value_f);
    if (scale_f != 0.0f)
    {
      scale_f = GenDivF(ratio_f, scale_f);
      ratio_f = (float) FUN_00345cc8(GenMulF(value_f, GenSubF(ratio_f, fvalue)));
      value_f = (float) FUN_00345cc8(GenMulF(fvalue, value_f));
      frame.slot_54 = object3->f32_c;
      frame.slot_60 = object3->f32_0;
      frame.slot_5c = object3->f32_4;
      frame.slot_58 = object3->f32_8;
      FUN_f959_003466a0(GenMulF(scale_f, ratio_f), &frame.slot_60);
      frame.slot_64 = object4->f32_c;
      frame.slot_68 = object4->f32_8;
      frame.slot_70 = object4->f32_0;
      frame.slot_6c = object4->f32_4;
      FUN_f959_003466a0(GenMulF(scale_f, value_f), &frame.slot_70);
      frame.slot_50 = frame.slot_60;
      frame.slot_4c = frame.slot_5c;
      frame.slot_48 = frame.slot_58;
      frame.slot_44 = frame.slot_54;
      FUN_776c_00346890(&frame.slot_50, &frame.slot_50, &frame.slot_70);
      object2->f32_4 = frame.slot_4c;
      object2->f32_0 = frame.slot_50;
      object2->f32_c = frame.slot_44;
      object2->f32_8 = frame.slot_48;
      return;
    }
    ratio_f = object3->f32_0;
  }
  object2->f32_0 = ratio_f;
  object2->f32_4 = object3->f32_4;
  object2->f32_8 = object3->f32_8;
  object2->f32_c = object3->f32_c;
  return;
}

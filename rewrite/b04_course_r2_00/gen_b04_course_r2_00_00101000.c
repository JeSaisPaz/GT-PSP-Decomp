/* GT PSP EBOOT 0x00101000 - leaf helper */
#include "b04_course_r2_00.h"
Arg0Object_0e669a *gen_b04_course_r2_00_00101000(Arg0Object_0e669a *object, Arg1Object_8ca78a *value2, void *value3, Arg3Object_0878d5 *object4, Arg3Object_0878d5 *object5)
{
  Frame_00101000 frame;
  s32 state;
  s32 status;
  float value_f;
  float scale_f;
  float ratio_f;
  state = FUN_00101594(&frame.slot_68, value3, object4, object5, &object4->f32_c, &object5->f32_c);
  if (state == 0)
  {
    status = FUN_1ba5_00101594(&frame.slot_68, value3, &object4->f32_c, &object5->f32_c, &object4->f32_18, &object5->f32_18);
    ratio_f = -1.0f;
    value_f = 0.0f;
    if (status == 0)
      goto label_1;
  }
  ratio_f = -1.0f;
  if (GenAbsF(frame.slot_60) < 3.4028235e+38f)
  {
    ratio_f = object4->f32_24;
    value_f = object5->f32_24;
    scale_f = value2->f32_14;
    if (value_f < ratio_f)
    {
      value_f = GenAddF(value_f, scale_f);
    }
    ratio_f = GenAddF(ratio_f, GenMulF(GenSubF(value_f, ratio_f), frame.slot_68));
    if (scale_f < ratio_f)
    {
      ratio_f = GenSubF(ratio_f, scale_f);
    }
  }
  if (state == 0)
  {
    frame.slot_5c = GenSubF(object4->f32_18, object4->f32_c);
    frame.slot_54 = GenSubF(object4->f32_20, object4->f32_14);
    frame.slot_b0 = GenSubF(object5->f32_18, object5->f32_c);
    frame.slot_a8 = GenSubF(object5->f32_20, object5->f32_14);
    frame.slot_58 = 0;
    frame.slot_ac = 0;
    FUN_776c_00346a68(&frame.slot_b0, &frame.slot_b0, &frame.slot_5c);
    frame.slot_a4 = frame.slot_b0;
    frame.slot_a0 = frame.slot_ac;
    frame.slot_9c = frame.slot_a8;
    FUN_f959_003465e8(frame.slot_68, &frame.slot_a4);
    frame.slot_98 = frame.slot_5c;
    frame.slot_94 = frame.slot_58;
    frame.slot_90 = frame.slot_54;
    FUN_776c_00346a34(&frame.slot_98, &frame.slot_98, &frame.slot_a4);
    frame.slot_50 = frame.slot_98;
    frame.slot_4c = frame.slot_94;
    frame.slot_48 = frame.slot_90;
    value_f = (float) FUN_a96f_00346720(&frame.slot_50);
    value_f = GenMulF(GenSqrtF(value_f), frame.slot_64);
  }
  else
  {
    frame.slot_5c = GenSubF(object4->f32_c, object4->f32_0);
    frame.slot_84 = GenSubF(object5->f32_14, object5->f32_8);
    frame.slot_8c = GenSubF(object5->f32_c, object5->f32_0);
    frame.slot_54 = GenSubF(object4->f32_14, object4->f32_8);
    frame.slot_58 = 0;
    frame.slot_88 = 0;
    FUN_776c_00346a68(&frame.slot_8c, &frame.slot_8c, &frame.slot_5c);
    frame.slot_80 = frame.slot_8c;
    frame.slot_7c = frame.slot_88;
    frame.slot_78 = frame.slot_84;
    FUN_f959_003465e8(frame.slot_68, &frame.slot_80);
    frame.slot_74 = frame.slot_5c;
    frame.slot_70 = frame.slot_58;
    frame.slot_6c = frame.slot_54;
    FUN_776c_00346a34(&frame.slot_74, &frame.slot_74, &frame.slot_80);
    frame.slot_50 = frame.slot_74;
    frame.slot_4c = frame.slot_70;
    frame.slot_48 = frame.slot_6c;
    value_f = (float) FUN_a96f_00346720(&frame.slot_50);
    value_f = GenMulF(GenSqrtF(value_f), GenSubF(frame.slot_64, 1.0f));
  }
  label_1:
  object->f32_0 = value_f;

  object->f32_4 = ratio_f;
  return object;
}

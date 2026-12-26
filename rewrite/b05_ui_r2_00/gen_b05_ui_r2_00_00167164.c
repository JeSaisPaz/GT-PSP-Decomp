/* GT PSP EBOOT 0x00167164 - leaf helper */
#include "b05_ui_r2_00.h"
Arg0Object_0e669a *gen_b05_ui_r2_00_00167164(Arg0Object_0e669a *object, Arg1Object_c258ab *value2)
{
  Frame_00167164 frame;
  float value_f;
  float scale_f;
  FUN_b940_0016635c(value2, 0, 0, &frame.slot_20, frame.slot_1c);
  scale_f = 0.0f;
  value_f = 0.0f;
  if (0.0f < frame.slot_20)
  {
    scale_f = GenDivF(value2->f32_bc, frame.slot_20);
  }
  if (0.0f < frame.slot_1c[0])
  {
    value_f = GenDivF(value2->f32_c0, frame.slot_1c[0]);
    object->f32_0 = scale_f;
  }
  else
  {
    object->f32_0 = scale_f;
  }
  object->f32_4 = value_f;
  return object;
}

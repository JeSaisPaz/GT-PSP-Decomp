/* GT PSP EBOOT 0x00167700 - leaf helper */
#include "b05_ui_r2_00.h"
float gen_b05_ui_r2_00_00167700(Arg0Object_957fcb *value)
{
  Frame_00167700 frame;
  float value_f;
  FUN_a67a_0016635c(value, 0, 0, 0, frame.slot_20);
  value_f = 0.0f;
  if (0.0f < frame.slot_20[0])
  {
    value_f = GenDivF(value->f32_c0, frame.slot_20[0]);
  }
  return value_f;
}

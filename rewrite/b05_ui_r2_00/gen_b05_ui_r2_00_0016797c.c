/* GT PSP EBOOT 0x0016797c - leaf helper */
#include "b05_ui_r2_00.h"
float gen_b05_ui_r2_00_0016797c(Arg0Object_2d6ad5 *value)
{
  Frame_0016797c frame;
  float value_f;
  FUN_91ba_0016635c(value, 0, 0, frame.slot_20, 0);
  value_f = 0.0f;
  if (0.0f < frame.slot_20[0])
  {
    value_f = GenDivF(value->f32_bc, frame.slot_20[0]);
  }
  return value_f;
}

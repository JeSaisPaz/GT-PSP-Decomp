/* GT PSP EBOOT 0x0034b8c4 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0034b8c4(void *value, void *value2)
{
  Frame_0034b8c4 frame;
  float value_f;
  value_f = (float) FUN_0044e4ec(value2);
  if (value_f < 0.9f)
  {
    FUN_0044e868(value2, &frame.slot_20, &frame.slot_1c, frame.slot_18);
    FUN_003486bc(value, frame.slot_20, frame.slot_1c, frame.slot_18[0]);
  }
  else
  {
    FUN_0044e7c0(value2, &frame.slot_20, &frame.slot_1c, frame.slot_18);
    FUN_00348804(value, frame.slot_20, frame.slot_1c, frame.slot_18[0]);
  }
  return;
}

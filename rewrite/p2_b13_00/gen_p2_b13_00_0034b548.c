/* GT PSP EBOOT 0x0034b548 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0034b548(void *value, void *value2)
{
  Frame_0034b548 frame;
  float value_f;
  value_f = (float) FUN_0044e4cc(value2);
  if (value_f < 0.9f)
  {
    thunk_FUN_0044e718(value2, &frame.slot_20, &frame.slot_1c, frame.slot_18);
    FUN_003486bc(value, frame.slot_20, frame.slot_1c, frame.slot_18[0]);
  }
  else
  {
    thunk_FUN_0044e670(value2, &frame.slot_20, &frame.slot_1c, frame.slot_18);
    FUN_00348804(value, frame.slot_20, frame.slot_1c, frame.slot_18[0]);
  }
  return;
}

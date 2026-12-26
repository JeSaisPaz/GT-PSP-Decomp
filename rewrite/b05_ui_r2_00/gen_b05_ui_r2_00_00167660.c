/* GT PSP EBOOT 0x00167660 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00167660(float value, float value2, u32 value3)
{
  Frame_00167660 frame;
  u32 result;
  FUN_30ac_0016635c(value3, frame.slot_2c, 0, 0, 0);
  frame.slot_30 = frame.slot_2c[0];
  result = FUN_00161d34(value, value2, &frame.slot_30);
  frame.slot_2c[0] = frame.slot_30;
  FUN_c1c1_001669c4(value3, frame.slot_2c, 0, 0, 0);
  return result;
}

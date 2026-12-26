/* GT PSP EBOOT 0x001675c0 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_001675c0(float value, float value2, u32 value3)
{
  Frame_001675c0 frame;
  u32 result;
  FUN_47b8_0016635c(value3, 0, frame.slot_2c, 0, 0);
  frame.slot_30 = frame.slot_2c[0];
  result = FUN_00161d34(value, value2, &frame.slot_30);
  frame.slot_2c[0] = frame.slot_30;
  FUN_49e1_001669c4(value3, 0, frame.slot_2c, 0, 0);
  return result;
}

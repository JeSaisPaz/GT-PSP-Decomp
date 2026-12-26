/* GT PSP EBOOT 0x001b0754 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b0754(u32 value, u32 value2, void *value3)
{
  Frame_001b0754 frame;
  u32 result;
  s32 state;
  FUN_001b0614(frame.slot_1c, value, value2);
  result = FUN_001af688(value, frame.slot_1c, value3);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), frame.slot_20);
  }
  return result;
}

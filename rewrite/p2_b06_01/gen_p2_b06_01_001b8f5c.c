/* GT PSP EBOOT 0x001b8f5c - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b8f5c(u32 value)
{
  Frame_001b8f5c frame;
  s32 state;
  state = FUN_e520_001b69b4(value);
  if (state != 0)
  {
    FUN_001b8e20(frame.slot_1c, value, state, gen_arru8_004a1da4);
    FUN_3d38_001b6f40(value, frame.slot_1c);
    if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), frame.slot_20);
    }
  }
  return;
}

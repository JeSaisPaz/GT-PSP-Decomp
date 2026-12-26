/* GT PSP EBOOT 0x001c87f8 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c87f8(s32 value, s32 value2)
{
  Frame_001c87f8 frame;
  s32 state;
  FUN_003815e0(value + 0xc, value2 + 0xc);
  FUN_003815e0(value + 0x10, value2 + 0x10);
  FUN_001c7fe4(frame.slot_1c, value2);
  FUN_001c82c4(value, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), frame.slot_20);
  }
  return;
}

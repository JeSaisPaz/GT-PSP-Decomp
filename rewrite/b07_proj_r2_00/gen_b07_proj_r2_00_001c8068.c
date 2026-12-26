/* GT PSP EBOOT 0x001c8068 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c8068(u32 value)
{
  Frame_001c8068 frame;
  u32 result;
  s32 state;
  FUN_001c8040(frame.slot_1c, value);
  result = FUN_00316bb0(GT_LOAD_P(u8, frame.slot_1c[0]));
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), frame.slot_20);
  }
  return result;
}

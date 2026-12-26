/* GT PSP EBOOT 0x001bd0c8 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bd0c8(u8 *value)
{
  Frame_001bd0c8 frame;
  s32 state;
  FUN_003304e0(value + 0x2b0);
  thunk_FUN_d970_00257ab8(frame.slot_28, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x264)) != frame.slot_28)
  {
    FUN_8cdc_00257ad8(value + 0x264, frame.slot_28[0]);
  }
  FUN_002579ec(frame.slot_28);
  FUN_00381eb8(&frame.slot_2c, gen_arru8_00488ae8, frame.slot_2f);
  FUN_6c6e_003815e0(value + 0x230, &frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_30);
  }
  return FUN_0033057c(value + 0x2b0);
}

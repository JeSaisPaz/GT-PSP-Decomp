/* GT PSP EBOOT 0x001bd440 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bd440(u8 *value, u32 value2, u32 value3)
{
  Frame_001bd440 frame;
  s32 state;
  (void) value2;
  FUN_003304e0(value + 0x2b0);
  FUN_d690_00381eb8(frame.slot_28, value3, frame.slot_2f);
  FUN_6c6e_003815e0(value + 0x230, frame.slot_28);
  if (((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), &frame.slot_30);
  }
  fn_str_mmoviepsp_001c1680(&frame.slot_2c, value + 0x22c);
  if (((void *) (value + 0x264)) != (&frame.slot_2c))
  {
    FUN_00257ad8(value + 0x264, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  FUN_0033057c(value + 0x2b0);
  return;
}

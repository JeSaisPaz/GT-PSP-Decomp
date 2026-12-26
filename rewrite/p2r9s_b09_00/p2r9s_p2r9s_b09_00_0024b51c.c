/* GT PSP EBOOT 0x0024b51c - leaf helper */
#include "p2r9s_b09_00.h"
u32 p2r9s_p2r9s_b09_00_0024b51c(s16 value)
{
  Frame_0024b51c frame;
  s32 state;
  frame.slot_20 = value;
  frame.slot_1e = (s16) (value + 1);
  frame.slot_1c = gen_u16_004db640;
  state = FUN_00373c14(&frame.slot_20, gen_arru8_004db570, gen_data_004db56c, 6, gen_code_0024b4a8);
  return (u8) (state != 0);
}

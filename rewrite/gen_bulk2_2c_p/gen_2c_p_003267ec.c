/* GT PSP EBOOT 0x003267ec - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_003267ec(void *value, u32 value2, void *value3, u32 value4, u32 value5)
{
  s32 state;
  u8 *value3_bytes = (u8 *) value3;
  (void) value2;
  state = gen_callee_00326680(GenFloatFromBits(0x3ea770caU), GenFloatFromBits(0x3f5bc524U), value3, value4, value5, 0);
  if ((-1) < state)
  {
    gen_callee_00375a88(value, (void *)(value3_bytes + 8), state);
  }
  return (u8) ((-1) < state);
}

/* GT PSP EBOOT 0x00214e48 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00214e48(Arg0Object_5c4f79 *value, u32 value2)
{
  s32 state;
  FUN_002594a0(value, value2);
  state = value->s32_14;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5c88);
  }
  return FUN_00277e18(state, value2);
}

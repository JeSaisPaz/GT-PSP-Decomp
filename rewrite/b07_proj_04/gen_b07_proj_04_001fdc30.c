/* GT PSP EBOOT 0x001fdc30 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fdc30(Arg0Object_31f1b8 *value, u32 value2)
{
  s32 state;
  for (state = value->s32_f4; state != 0; state = FUN_6e44_00164a38(state))
  {
    FUN_001fdb7c(value, value2, state);
  }

  return;
}

/* GT PSP EBOOT 0x003dbed4 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dbed4(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_00125978(value2 + 4);
  gen_callee2_00360654(value2);
  return;
}

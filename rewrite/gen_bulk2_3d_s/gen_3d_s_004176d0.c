/* GT PSP EBOOT 0x004176d0 - leaf helper */
#include "gen_bulk2_3d_s.h"

void gen_3d_s_004176d0(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_003070fc(value2);
  gen_callee2_00360654(value2);
  return;
}

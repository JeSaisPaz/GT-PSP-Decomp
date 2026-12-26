/* GT PSP EBOOT 0x004150a0 - leaf helper */
#include "gen_bulk2_3d_r.h"

void gen_3d_r_004150a0(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_00217380(value2);
  gen_callee2_00360654(value2);
  return;
}

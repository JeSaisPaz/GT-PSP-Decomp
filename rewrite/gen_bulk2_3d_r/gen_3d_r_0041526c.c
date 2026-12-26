/* GT PSP EBOOT 0x0041526c - leaf helper */
#include "gen_bulk2_3d_r.h"

void gen_3d_r_0041526c(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_002c7500(value2);
  gen_callee2_00360654(value2);
  return;
}

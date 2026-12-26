/* GT PSP EBOOT 0x0040e22c - leaf helper */
#include "gen_bulk2_3d_q.h"

void gen_3d_q_0040e22c(s32 value, s32 value2, u32 value3)
{
  if (value2 != value)
  {
    do
    {
      gen_callee_001f7570(value, value3);
      value = value + 0x10;
    }
    while (value2 != value);
  }
  return;
}

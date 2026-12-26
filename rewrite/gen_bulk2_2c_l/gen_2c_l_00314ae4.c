/* GT PSP EBOOT 0x00314ae4 - leaf helper */
#include "gen_bulk2_2c_l.h"

s32 gen_2c_l_00314ae4(s32 value)
{
  s32 offset;
  offset = gen_callee_003789e4(value, 0x3a);
  if (offset != 0)
  {
    value = offset + 1;
  }
  return value;
}

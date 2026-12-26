/* GT PSP EBOOT 0x00373954 - leaf helper */
#include "gen_bulk2_33_i.h"

u32 gen_33_i_00373954(s32 value)
{
  u32 result;
  if (value == 1)
  {
    value = gen_callee_00476918();
  }
  else
    if (value < 2)
  {
    if (value == 0)
    {
      value = gen_callee_00476910();
    }
  }
  else
    if (value == 2)
  {
    value = gen_callee_00476920();
  }
  result = 0xfffffff7;
  if ((-1) < value)
  {
    result = gen_callee_00476840(value);
  }
  return result;
}

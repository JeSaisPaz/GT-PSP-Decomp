/* GT PSP EBOOT 0x00373524 - leaf helper */
#include "gen_bulk2_33_i.h"

/* lseek(fd, offset, whence): fd 0/1/2 name the kernel stdio files; whence passes through */
u32 gen_33_i_00373524(s32 value, s32 offset, s32 whence)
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
    result = (u32) gen_callee_00476880(value, (s64) offset, whence);
  }
  return result;
}

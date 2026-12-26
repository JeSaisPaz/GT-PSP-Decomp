/* GT PSP EBOOT 0x001c9228 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c9228(Arg0Object_8d9149 *value, s32 value2)
{
  if (value->s32_120 == 0)
  {
    if (value2 != 0xfee6)
    {
      if (value2 < 0xfee7)
      {
        if (value2 == 0xfee4)
        {
          return 1;
        }
      }
      else
      {
        if (value2 == 0xff51)
        {
          return 1;
        }
        if (value2 == 0xff96)
        {
          return 1;
        }
      }
      return 0;
    }
  }
  else
    if (value2 != 0xff52)
  {
    if (value2 < 0xff53)
    {
      if ((value2 - 0xfee4U) < 2)
      {
        return 1;
      }
    }
    else
      if (value2 == 0xff97)
    {
      return 1;
    }
    return 0;
  }
  return 1;
}

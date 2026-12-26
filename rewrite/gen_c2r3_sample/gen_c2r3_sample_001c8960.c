/* GT PSP EBOOT 0x001c8960 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_c2r3_sample_001c8960(GenObj_c2r3_sample_arg0_8d9149 *value, s32 value2)
{
  if (value->f_120 == 0)
  {
    if (value2 != 0xfee7)
    {
      if (value2 < 0xfee8)
      {
        if (value2 == 0xfee5)
        {
          return 1;
        }
      }
      else
      {
        if (value2 == 0xff53)
        {
          return 1;
        }
        if (value2 == 0xff98)
        {
          return 1;
        }
      }
      return 0;
    }
  }
  else
    if (value2 != 0xff54)
  {
    if (value2 < 0xff55)
    {
      if ((value2 - 0xfee6U) < 2)
      {
        return 1;
      }
    }
    else
      if (value2 == 0xff99)
    {
      return 1;
    }
    return 0;
  }
  return 1;
}

/* GT PSP EBOOT 0x0036e704 - leaf helper */
#include "gen_bulk2_33_h.h"

u32 gen_33_h_0036e704(u8 value, GenObj_33_h_arg1_fb43e3 *value2)
{
  u32 result;
  if (value != 0xff)
  {
    value = value & 0x70;
    if (value == 0x20)
    {
      return value2->f_4d8;
    }
    if (value < 0x21)
    {
      if ((value != 0) && (value != 0x10))
      {
        gen_callee_00373b04();
      }
    }
    else
    {
      if (value == 0x40)
      {
        result = gen_callee_0036e6fc(value2);
        return result;
      }
      if (value != 0x50)
      {
        if (value != 0x30)
        {
          gen_callee_00373b04();
        }
        return value2->f_4dc;
      }
    }
  }
  return 0;
}

/* GT PSP EBOOT 0x00371edc - leaf helper */
#include "gen_bulk2_33_i.h"

u32 gen_33_i_00371edc(u32 value_word, GenObj_33_i_arg1_eb104c *value2)
{
  u8 value = (u8) value_word;
  if (value != 0xff)
  {
    value = value & 0x70;
    if (value == 0x20)
    {
      return value2->f_4;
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
      if (value == 0x30)
      {
        return value2->f_8;
      }
      if (value != 0x50)
      {
        gen_callee_00373b04();
      }
    }
  }
  return 0;
}

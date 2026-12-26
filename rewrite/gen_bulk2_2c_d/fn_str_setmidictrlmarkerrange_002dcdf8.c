/* GT PSP EBOOT 0x002dcdf8 - leaf helper */
#include "gen_bulk2_2c_d.h"

void *fn_str_setmidictrlmarkerrange_002dcdf8(u32 value, u32 value2, u32 value3)
{
  GenObj_2c_d_002dcdf8_tmp *entry;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d298);
  if (entry != 0)
  {
    if (((s32) (value3 | value2)) < 0)
    {
      value2 = 0xffffffff;
      entry->f_e7_u8 = 0xff;
    }
    else
    {
      entry->f_e7 = (s8) value3;
    }
    entry->f_e6 = (s8) value2;
  }
  return entry;
}

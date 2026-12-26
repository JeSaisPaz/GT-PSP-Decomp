/* GT PSP EBOOT 0x002ddc2c - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_str_getstrfreesize_002ddc2c(u32 value)
{
  GenObj_2c_d_002ddc2c_tmp *entry;
  u32 result;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d38c);
  result = 0xffffffff;
  if (entry != 0)
  {
    result = 0;
    if ((-1) < entry->f_22)
    {
      result = gen_callee_002d6a90((s32) entry->f_22);
    }
  }
  return result;
}

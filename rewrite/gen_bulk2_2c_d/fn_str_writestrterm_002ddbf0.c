/* GT PSP EBOOT 0x002ddbf0 - leaf helper */
#include "gen_bulk2_2c_d.h"

void fn_str_writestrterm_002ddbf0(u32 value)
{
  GenObj_2c_d_002ddbf0_tmp *entry;
  entry = gen_callee2_002d9cd4(value, gen_str_0048d37c);
  if ((entry != 0) && ((-1) < entry->f_22))
  {
    gen_callee_002d6ebc((s32) entry->f_22);
  }
  return;
}

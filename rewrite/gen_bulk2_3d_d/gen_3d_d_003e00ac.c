/* GT PSP EBOOT 0x003e00ac - leaf helper */
#include "gen_bulk2_3d_d.h"

u32 gen_3d_d_003e00ac(s32 value, u32 value2, u32 value3)
{
  GenObj_3d_d_003e00ac_tmp *entry;
  u32 word;
  gen_callee2_003304e0(value + 0xc);
  entry = gen_callee_003dfc80(value, value2, value3);
  gen_callee2_0033057c(value + 0xc);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_14;
  }
  return word;
}

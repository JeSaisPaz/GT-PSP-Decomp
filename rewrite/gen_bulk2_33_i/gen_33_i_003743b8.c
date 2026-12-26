/* GT PSP EBOOT 0x003743b8 - leaf helper */
#include "gen_bulk2_33_i.h"

GenObj_33_i_003743b8_ptr *gen_33_i_003743b8(u32 value, s32 value2)
{
  GenObj_33_i_003743b8_ptr *entry;
  entry = gen_callee_00331dac(value, (value2 * 0x5c) + 0xc);
  if (entry != 0)
  {
    entry->f_4 = value2;
    entry->f_0 = 0;
    GT_STORE_P(entry->f_8 , ((void *) entry) + 0xc);
    gen_callee_00332018(((void *) entry) + 0xc, 0, value2 * 0x5c);
  }
  return entry;
}

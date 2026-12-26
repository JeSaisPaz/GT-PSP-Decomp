/* GT PSP EBOOT 0x0033d320 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033d320(s32 value, u32 value2, u32 value3, GenObj_33_a_nt_arg3_9b69ff *value4, s32 value5)
{
  GenObj_33_a_nt_0033d320_tmp *entry;
  (void) value3;
  if ((value5 == 0x18) && ((entry = gen_callee_0033b098(value + 0x8dc, value2, value4->f_8, value4->f_c), entry != 0)))
  {
    entry->f_5 = 1;
  }
  return;
}

/* GT PSP EBOOT 0x00340e64 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_00340e64(s32 value, u32 value2, u32 value3, GenObj_33_a_nt_arg3_115078 *value4, s32 value5, u32 value6, u32 value7, u32 value8)
{
  GenObj_33_a_nt_00340e64_tmp *entry;
  if (value5 == 0x58)
  {
    entry = gen_callee_0033b098(value + 0x8dc, value2, value4->f_40, value4->f_44);
    if (entry == 0)
    {
      gen_callee_00340c10(value, value2, value3, value4, 0x58, value6, value7, value8);
      entry = gen_callee3_0033b098(value + 0x8dc, 0, value4->f_40, value4->f_44);
      if (entry == 0)
      {
        return;
      }
    }
    if (entry->f_28 < 2)
    {
      entry->f_28 = 2;
    }
  }
  return;
}

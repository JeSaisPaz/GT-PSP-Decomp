/* GT PSP EBOOT 0x0034e0f8 - leaf helper */
#include "gen_bulk2_33_c.h"

u32 gen_33_c_0034e0f8(u32 value, s8 value2)
{
  GenObj_33_c_0034e0f8_tmp *entry;
  s8 state;
  (void) value;
  entry = gen_callee3_0034df38(gt_ptr_from_u32(value));
  if (entry != 0)
  {
    state = '\0';
    if (entry->f_c != '\0')
    {
      state = entry->f_4;
    }
    if (state == value2)
    {
      return 1;
    }
  }
  return 0;
}

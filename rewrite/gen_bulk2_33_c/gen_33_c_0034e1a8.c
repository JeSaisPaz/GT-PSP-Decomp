/* GT PSP EBOOT 0x0034e1a8 - leaf helper */
#include "gen_bulk2_33_c.h"

u32 gen_33_c_0034e1a8(u32 value, s8 *object2)
{
  GenObj_33_c_0034e1a8_tmp *entry;
  s8 state;
  do
  {
    entry = gen_callee_0034df38(value);
    if (entry == 0)
    {
      return 0;
    }
    state = '\0';
    if (entry->f_c != '\0')
    {
      state = entry->f_4;
    }
    *object2 = state;
  }
  while (state == '\0');
  return 1;
}

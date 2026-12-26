/* GT PSP EBOOT 0x0033dfac - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033dfac(s32 value, u32 value2)
{
  GenObj_33_a_nt_0033dfac_ptr *entry;
  s32 state;
  u16 *handle;
  entry = gen_callee_0033b3c8(value + 0x8dc);
  if (entry != 0)
  {
    handle = GT_LOAD_P(void, entry->f_0);
    while (1)
    {
      state = gen_callee_0033b9e0(((void *) handle) + 18, value2);
      if ((state != 0) || ((state = gen_callee_0033b980(((void *) handle) + 18, value2), state != 0)))
      {
        gen_callee_0033df70(value, *handle);
        return;
      }
      entry = GT_LOAD_P(GenObj_33_a_nt_0033dfac_ptr, entry->f_8);
      if (entry == 0)
        break;
      handle = GT_LOAD_P(void, entry->f_0);
    }

  }
  return;
}

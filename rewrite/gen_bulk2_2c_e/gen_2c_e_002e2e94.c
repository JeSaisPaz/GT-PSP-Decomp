/* GT PSP EBOOT 0x002e2e94 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e2e94(GenObj_2c_e_arg0_2152eb *value, s32 value2)
{
  GenObj_2c_e_002e2e94_tmp *entry;
  entry = GT_LOAD_P(GenObj_2c_e_002e2e94_tmp, value->f_4);
  if (entry->f_8 < 0)
  {
    entry = 0;
  }
  while (1)
  {
    if (entry == 0)
    {
      return;
    }
    if (entry->f_14 == value2)
      break;
    entry = GT_LOAD_P(GenObj_2c_e_002e2e94_tmp, entry->f_4);
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
  }

  gen_callee2_002e2dcc((void *) entry);
  return;
}

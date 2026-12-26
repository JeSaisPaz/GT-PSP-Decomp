/* GT PSP EBOOT 0x002fd070 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002fd070(GenObj_2c_retry_arg0_e19320 *value, GenObj_2c_retry_arg1_e6b847 *value2)
{
  GenObj_2c_retry_002fd070_tmp *entry;
  void *handle;
  if ((-1) < value->f_4)
  {
    entry = ((void *) GT_LOAD_P(GenObj_2c_retry_002fd070_tmp, value2->f_60)) + (value->f_4 * 0x54);
    while (entry != 0)
    {
      handle = 0;
      if ((-1) < entry->f_52)
      {
        handle = ((void *) GT_LOAD_P(GenObj_2c_retry_002fd070_tmp, value2->f_60)) + (entry->f_52 * 0x54);
      }
      gen_callee_278649_002fd4bc(value2, entry);
      entry = handle;
    }

    value->f_4_u16 = 0xffff;
  }
  return;
}

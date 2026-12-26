/* GT PSP EBOOT 0x00300c78 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00300c78(GenObj_2c_retry_arg0_bb1a7e *value, GenObj_2c_retry_arg1_f4b48a *value2, void *value3)
{
  s16 state;
  GenObj_2c_retry_00300c78_tmp *entry;
  if ((-1) < value2->f_ec)
  {
    entry = ((void *) GT_LOAD_P(GenObj_2c_retry_00300c78_tmp, value->f_44)) + (value2->f_ec * 8);
    while (entry != 0)
    {
      if (entry->f_2 < 0)
      {
        gen_callee_990203_003006c0(value, value2, entry, value3);
        state = entry->f_6;
      }
      else
      {
        state = entry->f_6;
      }
      if (state < 0)
      {
        return;
      }
      entry = ((void *) GT_LOAD_P(GenObj_2c_retry_00300c78_tmp, value->f_44)) + (state * 8);
    }

  }
  return;
}

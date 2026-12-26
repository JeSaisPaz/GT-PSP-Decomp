/* GT PSP EBOOT 0x002ffe1c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002ffe1c(GenObj_2c_retry_arg0_89c386 *value, s32 value2, GenObj_2c_retry_arg2_f4b48a *value3, void *value4)
{
  s16 state;
  GenObj_2c_retry_002ffe1c_tmp *entry;
  if ((-1) < value3->f_ec)
  {
    entry = ((void *) GT_LOAD_P(GenObj_2c_retry_002ffe1c_tmp, value->f_44)) + (value3->f_ec * 8);
    while (entry != 0)
    {
      if (entry->f_2 == value2)
      {
        gen_callee_b873eb_002ffce4(value, value2, value3, entry, value4);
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
      entry = ((void *) GT_LOAD_P(GenObj_2c_retry_002ffe1c_tmp, value->f_44)) + (state * 8);
    }

  }
  return;
}

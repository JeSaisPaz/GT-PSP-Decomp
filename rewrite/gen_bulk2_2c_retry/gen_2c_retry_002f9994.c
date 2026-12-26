/* GT PSP EBOOT 0x002f9994 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002f9994(GenObj_2c_retry_arg0_a89b7a *value, GenObj_2c_retry_arg1_22696d *value2)
{
  GenObj_2c_retry_002f9994_tmp *entry;
  void *handle;
  if ((-1) < value->f_ec)
  {
    entry = ((void *) GT_LOAD_P(GenObj_2c_retry_002f9994_tmp, value2->f_44)) + (value->f_ec * 8);
    while (entry != 0)
    {
      handle = 0;
      if ((-1) < entry->f_6)
      {
        handle = ((void *) GT_LOAD_P(GenObj_2c_retry_002f9994_tmp, value2->f_44)) + (entry->f_6 * 8);
      }
      gen_callee_c8903e_002fd6f4(value2, entry);
      entry = handle;
    }

    value->f_ec_u16 = 0xffff;
  }
  return;
}

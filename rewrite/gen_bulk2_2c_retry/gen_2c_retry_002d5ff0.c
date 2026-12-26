/* GT PSP EBOOT 0x002d5ff0 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d5ff0(void)
{
  GenObj_2c_retry_002d5ff0_tmp *entry;
  if (gen_data_0053c5fc != 0)
  {
    while (1)
    {
      entry = GT_LOAD_P(void, gen_ptr_0053c604);
      if ((*((s32 *) (((void *) GT_LOAD_P(void, gen_ptr_0053c604)) + 8))) < 0)
      {
        entry = 0;
      }
      if (entry == 0)
        break;
      gen_callee_f41e7a_002d6528(entry->f_8);
    }

    gen_callee_a973cb_002d45c8(gen_data_0053c620);
    gen_data_0053c5fc = 0;
    gen_data_0053c624 = 0;
    gen_data_0053c600 = 0;
    GT_STORE_P(gen_ptr_0053c604 , 0);
    gen_data_0053c608 = 0;
    gen_data_0053c60c = 0;
    gen_data_0053c610 = 0;
    gen_data_0053c614 = 0;
    gen_data_0053c618 = 0;
    gen_data_0053c61c = 0;
    gen_data_0053c620 = 0;
  }
  return;
}

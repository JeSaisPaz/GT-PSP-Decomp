/* GT PSP EBOOT 0x00319f7c - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_00319f7c(void)
{
  GenObj_2c_n_00319f7c_tmp *entry;
  void *handle;
  entry = GT_LOAD_P(void, gen_ptr_00564adc);
  GT_STORE_P(gen_ptr_00564adc , 0);
  while (entry != 0)
  {
    handle = (void *) GT_LOAD_P(void, entry->f_14_ptr);
    entry->f_14 = 0;
    gen_callee_00319e24(entry);
    entry = handle;
  }

  return;
}

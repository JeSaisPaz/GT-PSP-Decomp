/* GT PSP EBOOT 0x000718c0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000718c0(GenObj_front_06_arg0_73b1ad *value)
{
  GenObj_front_06_000718c0_tmp *entry;
  GenObj_front_06_000718c0_tmp2 *entry2;
  entry2 = ((void *) (((void *) value) + (((u32) value->f_25) * 8))) + 0x10;
  entry = GT_LOAD_P(GenObj_front_06_000718c0_tmp, entry2->f_4);
  if (entry != 0)
  {
    entry = GT_LOAD_P(GenObj_front_06_000718c0_tmp, entry->f_8);
    GT_STORE_P(value->f_28_ptr1 , entry);
    GT_STORE_P(value->f_2c_ptr1 , ((void *) entry) + GT_LOAD_P(GenObj_front_06_000718c0_tmp, entry2->f_4)->f_4);
  }
  return;
}

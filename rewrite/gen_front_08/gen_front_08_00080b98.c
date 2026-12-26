/* GT PSP EBOOT 0x00080b98 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080b98(GenObj_front_08_arg0_9ed35a *value)
{
  GenObj_front_08_00080b98_ptr *entry;
  entry = (void *) GT_LOAD_P(void, value->f_48_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00080b98_1, GT_LOAD_P(GenVt_00080b98_ptr, entry->f_0)->f_8)(entry);
    value->f_48 = 0;
  }
  return;
}

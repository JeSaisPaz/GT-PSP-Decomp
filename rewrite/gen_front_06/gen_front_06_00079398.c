/* GT PSP EBOOT 0x00079398 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00079398(GenObj_front_06_arg0_99e125 *value)
{
  GenObj_front_06_00079398_ptr *entry;
  entry = GT_LOAD_P(GenObj_front_06_00079398_ptr, value->f_50);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00079398_1, GT_LOAD_P(GenVt_00079398_ptr, entry->f_0)->f_34)(entry);
  return;
}

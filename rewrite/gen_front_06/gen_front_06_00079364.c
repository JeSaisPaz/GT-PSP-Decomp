/* GT PSP EBOOT 0x00079364 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00079364(GenObj_front_06_arg0_f187e0 *value, u32 value2)
{
  GenObj_front_06_00079364_ptr *entry;
  entry = GT_LOAD_P(GenObj_front_06_00079364_ptr, value->f_50);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00079364_1, GT_LOAD_P(GenVt_00079364_ptr, entry->f_0)->f_24)(entry, gt_ptr_from_u32(value2));
  return;
}

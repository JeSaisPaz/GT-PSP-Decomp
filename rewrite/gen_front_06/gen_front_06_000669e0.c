/* GT PSP EBOOT 0x000669e0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000669e0(s32 value, GenObj_front_06_arg1_73d8b9 *object2)
{
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000669e0_1, GT_LOAD_P(GenVt_000669e0_object2, object2->f_0)->f_20)(object2, value + 100);
  return;
}

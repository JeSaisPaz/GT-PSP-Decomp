/* GT PSP EBOOT 0x0007dca4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007dca4(GenObj_front_06_arg0_4c2f8b *value)
{
  GenObj_front_06_0007dca4_ptr *entry;
  u32 result;
  if (GT_LOAD_P(GenObj_front_06_GenObjNest_0007dca4_1, value->f_c)->f_16f0 < 0)
  {
    return 0;
  }
  entry = gen_callee_e0c2e7_0006708c(value->f_8);
  result = GT_LOAD_FN(GenVfn_0007dca4_1, GT_LOAD_P(GenVt_0007dca4_ptr, entry->f_0)->f_34)(entry, *((u32 *) (((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_0007dca4_1, value->f_c)) + 0x16f0)));
  return result;
}

/* GT PSP EBOOT 0x0007dc38 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007dc38(GenObj_front_06_arg0_b67d9f *value, u32 value2)
{
  GenObj_front_06_0007dc38_ptr *entry;
  if (GT_LOAD_P(GenObj_front_06_GenObjNest_0007dc38_1, value->f_c)->f_16f0 < 0)
  {
    return;
  }
  entry = gen_callee_bd0c14_00067080(value->f_8);
  GT_LOAD_FN(GenVfn_0007dc38_1, GT_LOAD_P(GenVt_0007dc38_ptr, entry->f_0)->f_30)(entry, *((u32 *) (((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_0007dc38_1, value->f_c)) + 0x16f0)), value2);
  return;
}

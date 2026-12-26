/* GT PSP EBOOT 0x0005b66c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005b66c(GenObj_front_04_arg0_2a270a *object, u32 value2)
{
  GenObj_front_04_0005b66c_ptr *entry;
  u32 result;
  u32 result2;
  result = GT_LOAD_P(GenObj_front_04_GenObjNest_0005b66c_1, object->f_0)->f_5ac;
  entry = gen_callee_5a1c81_000d6588(result, value2);
  if (entry == 0)
  {
    return;
  }
  result2 = gen_callee_2ca749_000d76e4(result, value2);
  GT_LOAD_FN(GenVfn_0005b66c_1, GT_LOAD_P(GenVt_0005b66c_ptr, entry->f_0)->f_34)(entry, result2);
  return;
}

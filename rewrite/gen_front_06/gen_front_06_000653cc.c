/* GT PSP EBOOT 0x000653cc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_000653cc(s32 value, u32 value2, u32 value3)
{
  GenObj_front_06_000653cc_ptr *entry;
  u32 result;
  gen_callee_340e1e_003304e0(value);
  entry = gen_callee_1b893b_00066020(value + 0x1b0, value2, value3);
  result = 0;
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_000653cc_1, GT_LOAD_P(GenVt_000653cc_ptr, entry->f_0)->f_18)(entry);
  }
  gen_callee_811320_0033057c(value);
  return result;
}

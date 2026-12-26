/* GT PSP EBOOT 0x000335e0 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_000335e0(u32 value, s32 value2, GenObj_front02_arg2_683ec4 *object3)
{
  u32 result;
  s32 state;
  GenObj_front02_000335e0_ptr *entry;
  (void) value;
  if (value2 < 2)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_front02_000335e0_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00497a2c);
  }
  result = GT_LOAD_FN(GenVfn_000335e0_1, GT_LOAD_P(GenVt_000335e0_ptr, entry->f_0)->f_3c)(entry);
  entry = GT_LOAD_P(GenObj_front02_000335e0_ptr, object3->f_4);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00497a2c);
  }
  state = GT_LOAD_FN(GenVfn_000335e0_1, GT_LOAD_P(GenVt_000335e0_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_00127904(result, state != 0);
  return;
}

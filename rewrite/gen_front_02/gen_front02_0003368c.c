/* GT PSP EBOOT 0x0003368c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_0003368c(u32 value, s32 value2, GenObj_front02_arg2_ec1d6e *object3)
{
  u32 result;
  u32 result2;
  GenObj_front02_0003368c_ptr *entry;
  (void) value;
  if (value2 < 2)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_front02_0003368c_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00497a2c);
  }
  result = GT_LOAD_FN(GenVfn_0003368c_1, GT_LOAD_P(GenVt_0003368c_ptr, entry->f_0)->f_3c)(entry);
  entry = GT_LOAD_P(GenObj_front02_0003368c_ptr, object3->f_4);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00497a2c);
  }
  result2 = GT_LOAD_FN(GenVfn_0003368c_1, GT_LOAD_P(GenVt_0003368c_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_0012792c(result, result2);
  return;
}

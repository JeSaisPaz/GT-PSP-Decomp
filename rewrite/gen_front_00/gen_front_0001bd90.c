/* GT PSP EBOOT 0x0001bd90 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0001bd90(u32 value, s32 value2, GenObj_front_arg2_dc8d81 *object3)
{
  u32 result;
  GenObj_front_0001bd90_ptr *entry;
  (void) value;
  if (value2 < 1)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_front_0001bd90_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00495294);
  }
  result = GT_LOAD_FN(GenVfn_0001bd90_1, GT_LOAD_P(GenVt_0001bd90_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_0001baf8(result);
  return;
}

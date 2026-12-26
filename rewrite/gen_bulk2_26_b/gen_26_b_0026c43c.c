/* GT PSP EBOOT 0x0026c43c - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_0026c43c(GenObj_26_b_arg0_9b8602 *value, u32 value2, u32 value3)
{
  s32 state;
  u32 result;
  GenObj_26_b_0026c43c_ptr *entry;
  state = gen_callee_0026c424(value);
  if (state != 0)
  {
    return 0;
  }
  entry = GT_LOAD_P(GenObj_26_b_0026c43c_ptr, value->f_14);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac8fc);
  }
  result = GT_LOAD_FN(GenVfn_0026c43c_1, GT_LOAD_P(GenVt_0026c43c_ptr, entry->f_0)->f_10c)(entry, value2, value3);
  return result;
}

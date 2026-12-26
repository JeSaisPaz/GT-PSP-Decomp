/* GT PSP EBOOT 0x0026f3ac - leaf helper */
#include "gen_bulk2_26_b.h"

void *gen_26_b_0026f3ac(void *value, u32 value2, GenObj_26_b_arg2_990bf6 *object3)
{
  GenFrame_0026f3ac frame;
  u32 result;
  GenObj_26_b_0026f3ac_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_26_b_0026f3ac_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004acba8);
  }
  result = GT_LOAD_FN(GenVfn_0026f3ac_1, GT_LOAD_P(GenVt_0026f3ac_ptr, entry->f_0)->f_38)(entry);
  gen_callee_0026f34c(frame.f_20, result);
  gen_callee_00257a78(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}

/* GT PSP EBOOT 0x00293acc - leaf helper */
#include "gen_bulk2_26_e.h"

void *gen_26_e_00293acc(void *value, u32 value2, GenObj_26_e_arg2_2f0ef2 *object3)
{
  GenFrame_00293acc frame;
  u32 result;
  GenObj_26_e_00293acc_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_26_e_00293acc_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae298);
  }
  result = GT_LOAD_FN(GenVfn_00293acc_1, GT_LOAD_P(GenVt_00293acc_ptr, entry->f_0)->f_30)(entry);
  gen_callee_00293a6c(frame.f_20, result);
  gen_callee_00257a78(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}

/* GT PSP EBOOT 0x0027f1d0 - leaf helper */
#include "gen_bulk2_26_c.h"

void *gen_26_c_0027f1d0(void *value, u32 value2, GenObj_26_c_arg2_c6bebb *object3)
{
  GenFrame_0027f1d0 frame;
  GenObj_26_c_0027f1d0_ptr *entry;
  u64 operand;
  (void) value2;
  entry = GT_LOAD_P(GenObj_26_c_0027f1d0_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  operand = GT_LOAD_FN(GenVfn_0027f1d0_1, GT_LOAD_P(GenVt_0027f1d0_ptr, entry->f_0)->f_40)(entry);
  gen_callee_0027f160(frame.f_20, operand);
  gen_callee4_00257a78(value, frame.f_20);
  gen_callee2_002579ec(frame.f_20);
  return value;
}

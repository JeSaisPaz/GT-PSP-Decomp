/* GT PSP EBOOT 0x0027f50c - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_0027f50c(GenObj_26_c_arg0_f809e4 *value, u8 *object2, u32 value3, GenObj_26_c_arg3_3108f9 *object4)
{
  GenFrame_0027f50c frame;
  GenObj_26_c_0027f50c_ptr *entry;
  u64 self;
  u64 operand;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_c_0027f50c_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  self = (((u64) value->f_1c) << 32) | value->f_18;
  operand = GT_LOAD_FN(GenVfn_0027f50c_1, GT_LOAD_P(GenVt_0027f50c_ptr, entry->f_0)->f_40)(entry);
  gen_callee_0027f160(frame.f_30, self * operand);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee2_002579ec(frame.f_30);
}

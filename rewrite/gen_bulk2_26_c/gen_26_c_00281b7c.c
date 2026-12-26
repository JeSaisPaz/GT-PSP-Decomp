/* GT PSP EBOOT 0x00281b7c - leaf helper */
#include "gen_bulk2_26_c.h"

void *gen_26_c_00281b7c(void *value, u32 value2, GenObj_26_c_arg2_592cfd *object3)
{
  GenFrame_00281b7c frame;
  u32 result;
  GenObj_26_c_00281b7c_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_26_c_00281b7c_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad81c);
  }
  result = GT_LOAD_FN(GenVfn_00281b7c_1, GT_LOAD_P(GenVt_00281b7c_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_00281b1c(frame.f_20, result);
  gen_callee4_00257a78(value, frame.f_20);
  gen_callee2_002579ec(frame.f_20);
  return value;
}

/* GT PSP EBOOT 0x00292120 - leaf helper */
#include "gen_bulk2_26_d.h"

void *gen_26_d_00292120(void *value, u32 value2, GenObj_26_d_arg2_4b358b *object3)
{
  GenFrame_00292120 frame;
  u32 result;
  GenObj_26_d_00292120_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_26_d_00292120_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  result = GT_LOAD_FN(GenVfn_00292120_1, GT_LOAD_P(GenVt_00292120_ptr, entry->f_0)->f_34)(entry);
  gen_callee_002920c0(frame.f_20, result);
  gen_callee2_00257a78(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}

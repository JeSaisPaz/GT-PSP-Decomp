/* GT PSP EBOOT 0x0027863c - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_0027863c(u32 value, GenObj_26_c_arg1_1d9e25 *object2, void *value3)
{
  GenFrame_0027863c frame;
  GenObj_26_c_0027863c_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_c_0027863c_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad350);
  }
  GT_LOAD_FN(GenVfn_0027863c_1, GT_LOAD_P(GenVt_0027863c_ptr, entry->f_0)->f_5c)(frame.f_2c, entry);
  gen_callee_00257a78(frame.f_30, value3);
  gen_callee_0041c45c(value, frame.f_2c, frame.f_30);
  gen_callee2_002579ec(frame.f_30);
  gen_callee_00265d68(frame.f_2c);
  return;
}

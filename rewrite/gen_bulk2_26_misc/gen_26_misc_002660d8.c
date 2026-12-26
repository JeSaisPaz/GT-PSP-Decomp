/* GT PSP EBOOT 0x002660d8 - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_002660d8(GenObj_26_misc_arg0_5c4f79 *value, u32 *object2, u32 value3, GenObj_26_misc_arg3_c534fa *object4)
{
  GenFrame_002660d8 frame;
  GenObj_26_misc_002660d8_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_misc_002660d8_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac44c);
  }
  GT_LOAD_FN(GenVfn_002660d8_1, GT_LOAD_P(GenVt_002660d8_ptr, entry->f_0)->f_5c)(&frame.f_30, entry);
  gen_callee_00293a6c(frame.f_2c, value->f_14 != frame.f_30);
  if (object2 != frame.f_2c)
  {
    gen_callee_00257ad8(object2, frame.f_2c[0]);
  }
  gen_callee2_002579ec(frame.f_2c);
  gen_callee2_00265d68(&frame.f_30);
  return;
}

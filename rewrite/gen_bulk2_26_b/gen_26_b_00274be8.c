/* GT PSP EBOOT 0x00274be8 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_00274be8(u32 *object, GenObj_26_b_arg1_dac9cd *object2)
{
  GenFrame_00274be8 frame;
  GenObj_26_b_00274be8_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_00274be8_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ace38);
  }
  frame.f_20 = GT_LOAD_FN(GenVfn_00274be8_1, GT_LOAD_P(GenVt_00274be8_ptr, entry->f_0)->f_24)(entry);
  gen_callee4_00257ab8(frame.f_1c, &frame.f_20);
  if (object != frame.f_1c)
  {
    gen_callee_00257ad8(object, frame.f_1c[0]);
  }
  return gen_callee_002579ec(frame.f_1c);
}

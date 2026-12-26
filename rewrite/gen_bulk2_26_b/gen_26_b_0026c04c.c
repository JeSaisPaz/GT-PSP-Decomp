/* GT PSP EBOOT 0x0026c04c - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_0026c04c(s32 value, GenObj_26_b_arg1_b41b80 *object2)
{
  GenFrame_0026c04c frame;
  s32 state;
  GenObj_26_b_0026c04c_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_0026c04c_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac6b8);
  }
  GT_LOAD_FN(GenVfn_0026c04c_1, GT_LOAD_P(GenVt_0026c04c_ptr, entry->f_0)->f_c)(frame.f_1c, entry);
  gen_callee_003815e0(value + 0x14, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return;
}

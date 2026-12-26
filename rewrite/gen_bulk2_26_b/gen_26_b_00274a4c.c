/* GT PSP EBOOT 0x00274a4c - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_00274a4c(u32 *object, GenObj_26_b_arg1_f86935 *object2)
{
  GenFrame_00274a4c frame;
  u32 result;
  s32 state;
  GenObj_26_b_00274a4c_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_00274a4c_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ace38);
  }
  result = GT_LOAD_FN(GenVfn_00274a4c_1, GT_LOAD_P(GenVt_00274a4c_ptr, entry->f_0)->f_10)(entry);
  gen_callee2_00381eb8(&frame.f_2c, result, frame.f_2f);
  gen_callee_002692d4(frame.f_28, &frame.f_2c);
  if (object != frame.f_28)
  {
    gen_callee_00257ad8(object, frame.f_28[0]);
  }
  gen_callee_002579ec(frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return;
}

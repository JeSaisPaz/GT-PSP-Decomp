/* GT PSP EBOOT 0x00382708 - leaf helper */
#include "gen_bulk2_33_l.h"

void gen_33_l_00382708(s32 value, GenObj_33_l_arg1_d3f392 *object2)
{
  GenFrame_00382708 frame;
  s32 state;
  GenObj_33_l_00382708_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_l_00382708_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493ba4);
  }
  GT_LOAD_FN(GenVfn_00382708_1, GT_LOAD_P(GenVt_00382708_ptr, entry->f_0)->f_c)(frame.f_1c, entry);
  gen_callee_003815e0(value + 0x14, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee2_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return;
}

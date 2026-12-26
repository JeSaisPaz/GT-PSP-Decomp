/* GT PSP EBOOT 0x0026958c - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_0026958c(s32 value, u32 *object2, u32 value3, GenObj_26_misc_arg3_e60071 *object4)
{
  GenFrame_0026958c frame;
  s32 state;
  GenObj_26_misc_0026958c_ptr *entry;
  s32 state2;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_misc_0026958c_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac6b8);
  }
  GT_LOAD_FN(GenVfn_0026958c_1, GT_LOAD_P(GenVt_0026958c_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
  gen_callee_00385124(&frame.f_28, value + 0x14, &frame.f_2c);
  gen_callee_002692d4(&frame.f_24, &frame.f_28);
  if (object2 != (&frame.f_24))
  {
    gen_callee_00257ad8(object2, frame.f_24);
  }
  gen_callee2_002579ec(&frame.f_24);
  if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), frame.f_2f);
  }
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return;
}

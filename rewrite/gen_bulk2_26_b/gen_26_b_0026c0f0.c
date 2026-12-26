/* GT PSP EBOOT 0x0026c0f0 - leaf helper */
#include "gen_bulk2_26_b.h"

void *gen_26_b_0026c0f0(void *value, u32 value2, GenObj_26_b_arg2_b7febe *object3)
{
  GenFrame_0026c0f0 frame;
  s32 state;
  GenObj_26_b_0026c0f0_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_26_b_0026c0f0_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac6b8);
  }
  GT_LOAD_FN(GenVfn_0026c0f0_1, GT_LOAD_P(GenVt_0026c0f0_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
  gen_callee_002692d4(frame.f_28, &frame.f_2c);
  gen_callee_00257a78(value, frame.f_28);
  gen_callee_002579ec(frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
  }
  return value;
}

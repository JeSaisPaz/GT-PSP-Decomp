/* GT PSP EBOOT 0x0026d07c - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_0026d07c(GenObj_26_b_arg0_fda450 *object)
{
  GenFrame_0026d07c frame;
  s32 state;
  u32 word;
  state = gen_callee_0026d064(object);
  word = 0xffffffff;
  if (state == 0)
  {
    frame.f_20[0] = 0;
    state = GT_LOAD_FN(GenVfn_0026d07c_1, GT_LOAD_P(GenVt_0026d07c_object, object->f_0)->f_108)(object, frame.f_20, 1);
    word = 0xffffffff;
    if (state == 1)
    {
      word = (u32) frame.f_20[0];
    }
  }
  return word;
}

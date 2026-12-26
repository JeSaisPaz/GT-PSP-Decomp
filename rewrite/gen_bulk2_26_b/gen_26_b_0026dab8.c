/* GT PSP EBOOT 0x0026dab8 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_0026dab8(GenObj_26_b_arg0_81c870 *object, u8 value2)
{
  GenFrame_0026dab8 frame;
  s32 state;
  frame.f_20[0] = value2;
  state = GT_LOAD_FN(GenVfn_0026dab8_1, GT_LOAD_P(GenVt_0026dab8_object, object->f_0)->f_10c)(object, frame.f_20, 1);
  if (state != 1)
  {
    object->f_14 = 2;
  }
  return;
}

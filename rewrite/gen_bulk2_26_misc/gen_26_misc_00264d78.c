/* GT PSP EBOOT 0x00264d78 - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_00264d78(GenObj_26_misc_arg0_e96485 *object, u8 value2)
{
  GenFrame_00264d78 frame;
  frame.f_20[0] = value2;
  GT_LOAD_FN(GenVfn_00264d78_1, GT_LOAD_P(GenVt_00264d78_object, object->f_0)->f_108)(object, frame.f_20, 1);
  return;
}

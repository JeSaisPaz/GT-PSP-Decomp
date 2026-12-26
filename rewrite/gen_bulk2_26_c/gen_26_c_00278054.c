/* GT PSP EBOOT 0x00278054 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00278054(GenObj_26_c_arg0_33c902 *object, u32 value2, u32 value3)
{
  GenFrame_00278054 frame;
  gen_callee_00259438(frame.f_20);
  GT_LOAD_FN(GenVfn_00278054_1, GT_LOAD_P(GenVt_00278054_object, object->f_0)->f_10c)(object, frame.f_20, value2);
  GT_LOAD_FN(GenVfn_00278054_1, GT_LOAD_P(GenVt_00278054_object, object->f_0)->f_118)(object, frame.f_20, value3);
  gen_callee_002579ec(frame.f_20);
  return (u8) (frame.f_20[0] != 0);
}

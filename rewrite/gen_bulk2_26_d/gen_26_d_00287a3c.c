/* GT PSP EBOOT 0x00287a3c - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00287a3c(GenObj_26_d_arg0_ea9642 *object, u8 *object2)
{
  GenFrame_00287a3c frame;
  u8 result;
  result = GT_LOAD_FN(GenVfn_00287a3c_1, GT_LOAD_P(GenVt_00287a3c_object, object->f_0)->f_30)(object, object2);
  gen_callee2_00293a6c(frame.f_20, result ^ 1);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}

/* GT PSP EBOOT 0x00277fd0 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00277fd0(GenObj_26_c_arg0_3cc5ff *object, u32 value2, u32 value3)
{
  GenFrame_00277fd0 frame;
  gen_callee_00259438(frame.f_20);
  GT_LOAD_FN(GenVfn_00277fd0_1, GT_LOAD_P(GenVt_00277fd0_object, object->f_0)->f_10c)(object, frame.f_20, value3);
  GT_LOAD_FN(GenVfn_00277fd0_2, GT_LOAD_P(GenVt_00277fd0_object, object->f_0)->f_114)(object, value2, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return (u8) (frame.f_20[0] != 0);
}

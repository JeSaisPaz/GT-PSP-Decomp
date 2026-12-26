/* GT PSP EBOOT 0x00279bb0 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00279bb0(GenObj_26_c_arg0_918ef5 *object, u32 value2, u32 value3)
{
  GenFrame_00279bb0 frame;
  gen_callee_00259438(frame.f_2c);
  gen_callee_00279a34(frame.f_30, object, frame.f_2c, value3);
  gen_callee2_002579ec(frame.f_30);
  GT_LOAD_FN(GenVfn_00279bb0_1, GT_LOAD_P(GenVt_00279bb0_object, object->f_0)->f_114)(object, value2, frame.f_2c);
  gen_callee_002579ec(frame.f_2c);
  return (u8) (frame.f_2c[0] != 0);
}

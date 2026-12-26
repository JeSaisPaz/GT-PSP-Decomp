/* GT PSP EBOOT 0x00343d10 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_00343d10(GenObj_33_b_arg0_a5da20 *object, u32 value2, u32 value3, u32 value4, u32 value5, u8 value6)
{
  GenFrame_00343d10 frame;
  u32 result;
  gen_callee_00343ab8(frame.f_550);
  frame.f_548 = GT_LOAD_FN(GenVfn_00343d10_1, GT_LOAD_P(GenVt_00343d10_object, object->f_0)->f_3c)(object);
  frame.f_53c = value2;
  gen_callee_00343ae8(frame.f_550, value3, value4);
  result = GT_LOAD_FN(GenVfn_00343d10_2, GT_LOAD_P(GenVt_00343d10_object, object->f_0)->f_64)(object, frame.f_550, value5, value6);
  gen_callee_00343acc(frame.f_550);
  return result;
}

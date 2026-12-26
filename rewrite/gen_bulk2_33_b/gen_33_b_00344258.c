/* GT PSP EBOOT 0x00344258 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00344258(GenObj_33_b_arg0_ca0237 *object, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00344258 frame;
  u32 result;
  u32 result2;
  GenFp_00344258_ptr word;
  gen_callee_00343ab8(frame.f_558);
  frame.f_544 = value2;
  gen_callee_00343ae8(frame.f_558, value3, value4);
  gen_callee_0033ba98(frame.f_570);
  word = GT_LOAD_FN(GenFp_00344258_ptr, GT_LOAD_P(GenVt_00344258_object, object->f_0)->f_b0);
  result = gen_callee_00343bc0(frame.f_558, 0);
  result2 = gen_callee_00343bb4(frame.f_558);
  (*word)(object, frame.f_570, result, result2);
  gen_callee_00343acc(frame.f_558);
  return;
}

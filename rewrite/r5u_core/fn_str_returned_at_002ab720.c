/* GT PSP EBOOT 0x002ab720 - leaf helper */
#include "r5u_core.h"

void *fn_str_returned_at_002ab720(void *value, R5uObj_002ab720_object2 *object2)
{
  R5uFrame_002ab720 frame;
  void *handle;
  u32 result;
  s32 state;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 result5;
  u32 result6;
  void *handle2;
  u32 result7;
  r5u_callee_002a75dc(frame.f_2c);
  handle = r5u_callee_002a7a8c(frame.f_2c, r5u_arru8_004afa44);
  result = GT_LOAD_FN(R5uVfn_002ab720_1, GT_LOAD_P(R5uVt_002ab720_object2, object2->f_0)->f_24)(object2);
  result7 = r5u_callee_00277db0(result);
  result2 = r5u_callee2_002a7a8c(handle, result7);
  result3 = r5u_callee4_002a7a8c(result2, r5u_str_004afa48);
  result4 = r5u_callee2_002a7710(result3, ((void *) object2) + 0x14);
  result5 = r5u_callee4_002a7a8c(result4, r5u_arru8_004afa58);
  result6 = r5u_callee_002a78f0(result5, object2->f_18);
  r5u_callee4_002a7a8c(result6, r5u_arru8_004afa5c);
  handle2 = r5u_callee_002a7540(frame.f_2c);
  r5u_callee_00384f44(value, handle2);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return value;
}

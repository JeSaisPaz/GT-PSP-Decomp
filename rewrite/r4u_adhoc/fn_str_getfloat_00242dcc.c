/* GT PSP EBOOT 0x00242dcc - leaf helper */
#include "r4u_adhoc.h"

void fn_str_getfloat_00242dcc(s32 *object)
{
  R4uFrame_00242dcc frame;
  void *handle;
  s32 result;
  s32 result2;
  s32 result3;
  s32 result4;
  s32 state;
  r4u_callee_00265b3c(frame.f_30, r4u_str_004aaaa4);
  handle = r4u_callee_00257c20(0x38, 4);
  r4u_callee_0027a914(handle, frame.f_30);
  GT_STORE_P(frame.f_2c , handle);
  r4u_callee_00257ab8(frame.f_28, &frame.f_2c);
  r4u_callee_00265d68(frame.f_30);
  result = frame.f_28[0];
  if (frame.f_28[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aaab4);
  }
  r4u_callee2_00382fb0(result, r4u_str_004aaabc, (u32) (__UINTPTR_TYPE__) r4u_func_00243294);
  result2 = frame.f_28[0];
  if (frame.f_28[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aaab4);
  }
  r4u_callee2_00382fb0(result2, r4u_str_004aaac4, (u32) (__UINTPTR_TYPE__) r4u_func_002431a0);
  result3 = frame.f_28[0];
  if (frame.f_28[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aaab4);
  }
  r4u_callee2_00382fb0(result3, r4u_str_004aaad0, (u32) (__UINTPTR_TYPE__) r4u_func_002430a8);
  result4 = frame.f_28[0];
  if (frame.f_28[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aaab4);
  }
  r4u_callee2_00382fb0(result4, r4u_str_004aaadc, (u32) (__UINTPTR_TYPE__) r4u_func_00242f64);
  if (frame.f_28[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aaab4);
  }
  r4u_callee2_00382fb0(frame.f_28[0], r4u_str_004aaaec, (u32) (__UINTPTR_TYPE__) r4u_func_00242f64);
  state = *object;
  if (state == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aaab4);
  }
  r4u_callee_00278e50(state, frame.f_28);
  r4u_callee2_002579ec(frame.f_28);
  return;
}

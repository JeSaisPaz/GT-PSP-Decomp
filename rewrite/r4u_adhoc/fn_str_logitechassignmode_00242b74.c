/* GT PSP EBOOT 0x00242b74 - leaf helper */
#include "r4u_adhoc.h"

void fn_str_logitechassignmode_00242b74(s32 *object)
{
  R4uFrame_00242b74 frame;
  GT_PTR32(u8) *handle;
  void *handle2;
  u8 *handle3;
  s32 state;
  GT_PTR32(u8) *cursor;
  r4u_callee_00265b3c(frame.f_40, r4u_str_004aa940);
  handle2 = r4u_callee_00257c20(0x38, 4);
  r4u_callee_0027a914(handle2, frame.f_40);
  GT_STORE_P(frame.f_3c , handle2);
  r4u_callee_00257ab8(&frame.f_34, &frame.f_3c);
  r4u_callee_00265d68(frame.f_40);
  cursor = r4u_tbl_004db3e8;
  do
  {
    state = frame.f_34;
    if (frame.f_34 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aa954);
    }
    handle3 = GT_LOAD_P(u8, *cursor);
    handle = cursor + 1;
    cursor = cursor + 2;
    r4u_callee2_00281b1c(frame.f_38, GT_LOAD_P(u8, *handle));
    r4u_callee_00382e98(state, handle3, frame.f_38);
    r4u_callee_002579ec(frame.f_38);
  }
  while (cursor != r4u_tbl_004db3f8);
  state = *object;
  if (state == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aa954);
  }
  r4u_callee_00278e50(state, &frame.f_34);
  r4u_callee2_002579ec(&frame.f_34);
  return;
}

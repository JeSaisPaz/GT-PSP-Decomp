/* GT PSP EBOOT 0x00241530 - leaf helper */
#include "r4u_adhoc.h"

void fn_str_adhocmatchingmode_00241530(s32 *object)
{
  R4uFrame_00241530 frame;
  GT_PTR32(u8) *handle;
  void *handle2;
  u8 *handle3;
  s32 state;
  GT_PTR32(u8) *cursor;
  r4u_callee_00265b3c(frame.f_40, r4u_str_004a9f30);
  handle2 = r4u_callee_00257c20(0x38, 4);
  r4u_callee_0027a914(handle2, frame.f_40);
  GT_STORE_P(frame.f_3c , handle2);
  r4u_callee_00257ab8(&frame.f_34, &frame.f_3c);
  r4u_callee_00265d68(frame.f_40);
  cursor = r4u_tbl_004dad60;
  do
  {
    state = frame.f_34;
    if (frame.f_34 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9f44);
    }
    handle3 = GT_LOAD_P(u8, *cursor);
    handle = cursor + 1;
    cursor = cursor + 2;
    r4u_callee2_00281b1c(frame.f_38, GT_LOAD_P(u8, *handle));
    r4u_callee_00382e98(state, handle3, frame.f_38);
    r4u_callee_002579ec(frame.f_38);
  }
  while (cursor != r4u_tbl_004dad78);
  state = *object;
  if (state == 0)
  {
    r4u_callee_00257b7c(r4u_str_004a9f44);
  }
  r4u_callee_00278e50(state, &frame.f_34);
  r4u_callee2_002579ec(&frame.f_34);
  return;
}

/* GT PSP EBOOT 0x00254bb8 - leaf helper */
#include "r4u_st.h"

s32 r4u_st_00254bb8(R4uObj_00254bb8_value *value)
{
  R4uFrame_00254bb8 frame;
  s32 result;
  r4u_callee_00272aa0(frame.f_20);
  r4u_callee_00273c54(value->f_4, frame.f_20, r4u_arru8_004f2fe0, 0, 0);
  result = frame.f_20[0];
  if (frame.f_20[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab878);
  }
  r4u_callee_00257a28(result);
  r4u_callee2_002579ec(frame.f_20);
  return frame.f_20[0];
}

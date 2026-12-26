/* GT PSP EBOOT 0x00253d74 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_00253d74(u32 *object, u32 value2, s32 value3, u32 value4)
{
  R4uFrame_00253d74 frame;
  (void) value2;
  if (value3 == 0)
  {
    r4u_callee_00253854(&frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab7ec);
    }
    r4u_callee_00252884(frame.f_28, frame.f_2c);
    if (object != frame.f_28)
    {
      r4u_callee_00257ad8(object, frame.f_28[0]);
    }
    r4u_callee_002579ec(frame.f_28);
    r4u_callee2_002579ec(&frame.f_2c);
  }
  else
    if (value3 == 1)
  {
    r4u_callee_00253854(&frame.f_30, gt_ptr_from_u32(value2));
    if (frame.f_30 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab7ec);
    }
    r4u_callee_00252824(frame.f_30, value4);
    r4u_callee2_002579ec(&frame.f_30);
  }
  return;
}

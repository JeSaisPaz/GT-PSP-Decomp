/* GT PSP EBOOT 0x00251da0 - leaf helper */
#include "r4u_st.h"

u32 fn_str_strecord_00251da0(u32 value, u32 value2, u32 value3)
{
  R4uFrame_00251da0 frame;
  u32 result;
  (void) value2;
  r4u_callee_00253854(frame.f_20, gt_ptr_from_u32(value2));
  if (frame.f_20[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab750);
  }
  result = r4u_callee_00259444(value);
  r4u_callee_002525c0(frame.f_20[0], result, value3);
  return r4u_callee2_002579ec(frame.f_20);
}

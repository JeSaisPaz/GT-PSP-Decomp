/* GT PSP EBOOT 0x00251e94 - leaf helper */
#include "r4u_st.h"

u32 fn_str_strecord_00251e94(u32 value, u32 *object2, u32 value3)
{
  R4uFrame_00251e94 frame;
  u32 result;
  r4u_callee2_00253854(&frame.f_30, value3);
  if (frame.f_30 == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab750);
  }
  result = r4u_callee_00259444(value);
  r4u_callee_00252630(frame.f_2c, frame.f_30, result);
  if (object2 != frame.f_2c)
  {
    r4u_callee_00257ad8(object2, frame.f_2c[0]);
  }
  r4u_callee_002579ec(frame.f_2c);
  return r4u_callee2_002579ec(&frame.f_30);
}

/* GT PSP EBOOT 0x0025abcc - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025abcc(R4uObj_0025abcc_value *value, u8 *object2)
{
  u64 code;
  R4uFrame_0025abcc frame;
  u32 offset;
  u32 state;
  offset = value->f_18;
  state = offset - 1;
  value->f_18 = state;
  value->f_1c_u32 = (((u32) (state < offset)) + value->f_1c) + (-1);
  code = ((((u64) value->f_1c_u32) << 32) | value->f_18);
  r4u_callee_00259ee8(frame.f_20, 0, (u32) code, (u32) (code >> 32));
  if (((void *) object2) != frame.f_20)
  {
    r4u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r4u_callee2_002579ec(frame.f_20);
}

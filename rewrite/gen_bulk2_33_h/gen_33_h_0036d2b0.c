/* GT PSP EBOOT 0x0036d2b0 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036d2b0(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0036d2b0 frame;
  void *handle;
  frame.f_70 = value;
  frame.f_6c = value2;
  frame.f_68 = value3;
  frame.f_64 = value4;
  gen_callee_0036e314(&frame.f_70, frame.f_60);
  gen_callee_0036e314(&frame.f_68, frame.f_48);
  frame.f_44 = frame.f_44 ^ 1;
  handle = gen_callee_0036cf70(frame.f_60, frame.f_48, frame.f_30);
  return gen_callee_0036e030(handle);
}

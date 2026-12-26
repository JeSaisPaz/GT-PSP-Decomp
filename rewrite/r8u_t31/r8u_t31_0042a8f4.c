/* GT PSP EBOOT 0x0042a8f4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042a8f4(s32 value, void *value2, void *value3)
{
  GenFrame_0042a8f4 frame;
  void *handle;
  if (((R8U_A((void *) value2) - value) >> 2) < 0x11)
  {
    gen_callee_0042a7c4(value, value2, value3);
  }
  else
  {
    handle = R8U_P(value + 0x40);
    gen_callee_0042a7c4(value, handle, value3);
    for (; R8U_A(handle) != R8U_A(value2); handle = R8U_P(R8U_A((void *) handle) + 4))
    {
      gen_callee3_00272abc(frame.f_30, handle);
      gen_callee2_0042a724(handle, frame.f_30, value3);
      gen_callee_002579ec(frame.f_30);
    }

  }
  return;
}

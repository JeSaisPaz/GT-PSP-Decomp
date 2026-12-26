/* GT PSP EBOOT 0x00445140 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00445140(void *value, s16 *object2, GenObj_t31_arg2_cd63f9 *object3)
{
  GenFrame_00445140 frame;
  s16 *handle;
  frame.f_14 = object3->f_4;
  frame.f_20 = object3->f_0;
  frame.f_18 = frame.f_20;
  if (((s32) (R8U_A(object2) - R8U_A((void *) value)) >> 1) < 0x11)
  {
    gen_callee_00445038(value, object2, &frame.f_18);
  }
  else
  {
    handle = (s16 *) R8U_P(R8U_P(R8U_A((void *) value) + 0x20));
    gen_callee_00445038(value, handle, &frame.f_18);
    frame.f_1c = frame.f_14;
    for (; R8U_A(handle) != R8U_A(object2); handle = R8U_P(R8U_A((void *) handle) + 2))
    {
      gen_callee2_00444fc4(handle, (s32) (*handle), &frame.f_20);
    }

  }
  return;
}

/* GT PSP EBOOT 0x0042a7c4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042a7c4(u32 *object, u32 *object2, GenObj_t31_arg2_571ee5 *object3)
{
  GenFrame_0042a7c4 frame;
  s32 state;
  u32 *handle;
  s32 offset;
  u32 *handle2;
  u32 *handle3;
  if ((R8U_A(object2) != R8U_A(object)) && ((handle2 = R8U_P(R8U_A((void *) object) + 4), R8U_A(object2) != R8U_A(handle2))))
  {
    do
    {
      gen_callee_00272abc(frame.f_3c, handle2);
      state = GT_LOAD_FN(GenVfn_0042a7c4_1, GT_LOAD_P(GenVt_0042a7c4_object3, object3->f_0)->f_8)(object3, frame.f_3c, object);
      if (state == 0)
      {
        gen_callee_00272abc(frame.f_40, frame.f_3c);
        gen_callee_0042a724(handle2, frame.f_40, object3);
        gen_callee_002579ec(frame.f_40);
      }
      else
      {
        state = (((s32) R8U_A(handle2)) - ((s32) R8U_A(object))) >> 2;
        if (0 < state)
        {
          offset = 0;
          handle = handle2;
          handle3 = handle2;
          while (1)
          {
            handle3 = R8U_P(R8U_A((void *) handle3) + (-4));
            offset = offset + 1;
            if (R8U_A(handle) != R8U_A(handle3))
            {
              gen_callee_00257ad8(handle, *handle3);
            }
            if (offset == state)
              break;
            handle = R8U_P(R8U_A((void *) handle) + (-4));
          }

        }
        if (R8U_A(object) != R8U_A(frame.f_3c))
        {
          gen_callee2_00257ad8(object, R8U_P(frame.f_3c[0]));
        }
      }
      handle2 = R8U_P(R8U_A((void *) handle2) + 4);
      gen_callee_002579ec(frame.f_3c);
    }
    while (R8U_A(object2) != R8U_A(handle2));
  }
  return;
}

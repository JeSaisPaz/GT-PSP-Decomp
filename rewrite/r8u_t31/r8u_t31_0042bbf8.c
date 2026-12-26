/* GT PSP EBOOT 0x0042bbf8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042bbf8(s32 *object, s32 *object2)
{
  GenFrame_0042bbf8 frame;
  u8 *handle;
  s32 state;
  if (R8U_A(object) != R8U_A(object2))
  {
    handle = R8U_P(*object);
    while (1)
    {
      object = R8U_P(R8U_A((void *) object) + 4);
      if ((R8U_A((void *) R8U_P(R8U_P(R8U_A(handle) + (-0xc)))) != R8U_A(gen_arru8_00570fd0)) && ((state = gen_callee_0035c804(R8U_P(R8U_A(handle) + (-4)), 0xffffffff), state < 1)))
      {
        gen_callee_0038142c((u32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))), frame.f_30);
      }
      if (R8U_A(object2) == R8U_A(object))
        break;
      handle = R8U_P(*object);
    }

  }
  return;
}

/* GT PSP EBOOT 0x0042aa68 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042aa68(s32 value, s32 value2, s32 value3, u32 *object4, GenObj_t31_arg4_820ac0 *object5)
{
  s32 state;
  u32 *handle;
  u32 *handle2;
  s32 state2;
  handle2 = (u32 *) R8U_P(R8U_P(value + (value2 * 4)));
  if (value3 < value2)
  {
    (void) state;
    while (1)
    {
      state2 = (value2 + (-1)) / 2;
      handle2 = (u32 *) R8U_P(R8U_P(value + (state2 * 4)));
      state = GT_LOAD_FN(GenVfn_0042aa68_1, GT_LOAD_P(GenVt_0042aa68_object5, object5->f_0)->f_8)(object5, handle2, object4);
      handle = (u32 *) R8U_P(R8U_P(value + (value2 * 4)));
      if (state == 0)
        break;
      if (R8U_A(handle) != R8U_A(handle2))
      {
        gen_callee_00257ad8(handle, *handle2);
      }
      if (state2 <= value3)
        goto label_1;
      (void) state;
      value2 = state2;
    }

    handle2 = handle;
  }
  label_1:
  if (R8U_A(object4) == R8U_A(handle2))
  {
    return;
  }

  gen_callee_00257ad8(handle2, *object4);
  return;
}

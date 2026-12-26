/* GT PSP EBOOT 0x0042a0ac - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 *r8u_t31_0042a0ac(GenObj_t31_arg0_2111a3 *value, u32 *object2)
{
  u32 *handle;
  u32 *handle2;
  s32 offset;
  s32 state;
  handle2 = R8U_P(R8U_A((void *) object2) + 4);
  handle = GT_LOAD_P(void, value->f_4);
  if ((R8U_A(handle2) != R8U_A(handle)) && ((state = (((s32) R8U_A(handle)) - ((s32) R8U_A(handle2))) >> 2, 0 < state)))
  {
    offset = 0;
    handle = object2;
    do
    {
      offset = offset + 1;
      if (R8U_A(handle2) != R8U_A(handle))
      {
        gen_callee_00257ad8(handle, *handle2);
      }
      handle2 = R8U_P(R8U_A((void *) handle2) + 4);
      handle = R8U_P(R8U_A((void *) handle) + 4);
    }
    while (offset != state);
    handle = GT_LOAD_P(void, value->f_4);
  }
  GT_STORE_P(value->f_4 , R8U_P(R8U_A((void *) handle) + (-4)));
  gen_callee2_002579ec((void *) GT_LOAD_P(void, value->f_4));
  return object2;
}

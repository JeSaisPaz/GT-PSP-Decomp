/* GT PSP EBOOT 0x0037c874 - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_0037c874(u32 *object, u32 value2, s32 value3, u32 value4, u32 *object5)
{
  s32 state;
  if (value3 == 0)
  {
    state = gen_callee_0037c948(object, 0, gen_arru8_00493584, 1);
  }
  else
  {
    state = gen_callee2_0037c948((u32) ((__UINTPTR_TYPE__) object), (u16 *) ((__UINTPTR_TYPE__) value2), (u8 *) ((__INTPTR_TYPE__) value3), (s32) value4);
  }
  if (state == (-1))
  {
    *object5 = 0;
    state = -1;
    *object = 0x8a;
  }
  return state;
}

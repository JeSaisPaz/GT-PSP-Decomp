/* GT PSP EBOOT 0x002816b4 - leaf helper */
#include "p2r9g_b10_00.h"
s32 p2r9g_p2r9g_b10_00_002816b4(Arg0Object_bb7ad9 *object, u32 value2)
{
  u32 state;
  s32 word;
  state = GT_LOAD_FN(Vcall_002816b4_1, GT_LOAD_P(Vtable_002816b4_object, object->ptr_0)->ptr_d8)(object);
  word = 0;
  if (value2 < state)
  {
    word = (((s32) ((__INTPTR_TYPE__) object)) + value2) + 0x14;
  }
  return word;
}

/* GT PSP EBOOT 0x00291c58 - leaf helper */
#include "p2r9g_b10_00.h"
s32 p2r9g_p2r9g_b10_00_00291c58(Arg0Object_772dc6 *object, u32 value2)
{
  u32 state;
  s32 word;
  state = GT_LOAD_FN(Vcall_00291c58_1, GT_LOAD_P(Vtable_00291c58_object, object->ptr_0)->ptr_d8)(object);
  word = 0;
  if (value2 < state)
  {
    word = (((s32) ((__INTPTR_TYPE__) object)) + value2) + 0x14;
  }
  return word;
}

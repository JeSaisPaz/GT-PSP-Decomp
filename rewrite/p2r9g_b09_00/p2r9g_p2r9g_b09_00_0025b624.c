/* GT PSP EBOOT 0x0025b624 - leaf helper */
#include "p2r9g_b09_00.h"
s32 p2r9g_p2r9g_b09_00_0025b624(Arg0Object_68576b *object, u32 value2)
{
  u32 state;
  s32 word;
  state = GT_LOAD_FN(Vcall_0025b624_1, GT_LOAD_P(Vtable_0025b624_object, object->ptr_0)->ptr_d8)(object);
  word = 0;
  if (value2 < state)
  {
    word = (((s32) ((__INTPTR_TYPE__) object)) + value2) + 0x14;
  }
  return word;
}

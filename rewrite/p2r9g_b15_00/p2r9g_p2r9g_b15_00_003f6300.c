/* GT PSP EBOOT 0x003f6300 - leaf helper */
#include "p2r9g_b15_00.h"
s32 *p2r9g_p2r9g_b15_00_003f6300(s32 *object, s32 value2, Arg2Object_169df9 *object3)
{
  s32 offset;
  s32 delta;
  LocalView_p2r9g_b15_00_003f6300_ptr *object_ptr;
  offset = (value2 - ((s32) ((__INTPTR_TYPE__) object))) >> 3;
  if (0 < offset)
  {
    do
    {
      delta = offset >> 1;
      object_ptr = (LocalView_p2r9g_b15_00_003f6300_ptr *) (((u8 *) object) + ((delta * 2) * 4));
      if ((GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003f6300_1, object_ptr->ptr_0)->s32_134 <= GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003f6300_1, object3->ptr_0)->s32_134) && ((GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003f6300_1, object_ptr->ptr_0)->s32_134 < GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003f6300_1, object3->ptr_0)->s32_134) || (object_ptr->s32_4 <= object3->s32_4)))
      {
        object = ((void *) object_ptr) + 8;
        delta = (offset - delta) + (-1);
      }
      offset = delta;
    }
    while (0 < offset);
  }
  return object;
}

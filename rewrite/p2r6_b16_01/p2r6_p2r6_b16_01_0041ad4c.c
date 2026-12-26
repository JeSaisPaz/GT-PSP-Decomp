/* GT PSP EBOOT 0x0041ad4c - leaf helper */
#include "p2r6_b16_01.h"
LocalView_p2r6_b16_01_0041ad4c_tmp *p2r6_p2r6_b16_01_0041ad4c(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_339e38 *value3, Arg3Object_31e67e *object4)
{
  LocalView_p2r6_b16_01_0041ad4c_tmp *object_ptr;
  s32 word;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, object4->s32_0 < value3->s32_10)))))
  {
    result = 1;
  }
  object_ptr = FUN_00257c20(0x18, 4);
  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-0x10))))
  {
    word = object4->s32_4;
    object_ptr->s32_10 = object4->s32_0;
    object_ptr->s32_14 = word;
  }
  FUN_0035b2b8(result, object_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return object_ptr;
}

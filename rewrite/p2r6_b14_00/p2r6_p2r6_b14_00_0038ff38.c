/* GT PSP EBOOT 0x0038ff38 - leaf helper */
#include "p2r6_b14_00.h"
LocalView_p2r6_b14_00_0038ff38_tmp2 *p2r6_p2r6_b14_00_0038ff38(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_339e38 *value3, Arg3Object_fab0d9 *object4)
{
  s32 word;
  LocalView_p2r6_b14_00_0038ff38_tmp2 *object_ptr;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, object4->s32_0 < value3->s32_10)))))
  {
    result = 1;
  }
  object_ptr = FUN_7699_00331da0(0x18);
  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-0x10))))
  {
    word = object4->u8_4;
    object_ptr->s32_10 = object4->s32_0;
    object_ptr->s8_14 = (s8) word;
  }
  FUN_0035b2b8(result, object_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return object_ptr;
}

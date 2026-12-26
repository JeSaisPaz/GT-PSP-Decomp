/* GT PSP EBOOT 0x003f581c - leaf helper */
#include "p2r6_b15_01.h"
LocalView_p2r6_b15_01_003f581c_tmp *p2r6_p2r6_b15_01_003f581c(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_9d3597 *value3, Arg3Object_cd63f9 *object4)
{
  LocalView_p2r6_b15_01_003f581c_tmp *object_ptr;
  u32 word;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, object4->u32_0 < value3->u32_10)))))
  {
    result = 1;
  }
  object_ptr = FUN_00257c20(0x18, 4);
  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-0x10))))
  {
    word = object4->u32_4;
    object_ptr->u32_10 = object4->u32_0;
    object_ptr->u32_14 = word;
  }
  FUN_0035b2b8(result, object_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return object_ptr;
}

/* GT PSP EBOOT 0x00390d30 - leaf helper */
#include "p2r6_b14_00.h"
Arg2Object_339e38 *p2r6_p2r6_b14_00_00390d30(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_339e38 *value3, s32 *object4)
{
  Arg2Object_339e38 *object_ptr;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, (*object4) < value3->s32_10)))))
  {
    result = 1;
  }
  object_ptr = FUN_7699_00331da0(0x18);
  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-0x10))))
  {
    object_ptr->s32_10 = *object4;
    FUN_422e_0039032c(((void *) object_ptr) + 0x14, (s32 *) (((u8 *) object4) + 4));
  }
  FUN_0035b2b8(result, object_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return object_ptr;
}

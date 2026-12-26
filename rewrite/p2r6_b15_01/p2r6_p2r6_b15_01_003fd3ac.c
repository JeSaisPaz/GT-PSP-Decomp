/* GT PSP EBOOT 0x003fd3ac - leaf helper */
#include "p2r6_b15_01.h"
Arg2Object_9d3597 *p2r6_p2r6_b15_01_003fd3ac(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_9d3597 *value3, u32 *object4)
{
  Arg2Object_9d3597 *object_ptr;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, (*object4) < value3->u32_10)))))
  {
    result = 1;
  }
  object_ptr = FUN_00257c20(0x18, 4);
  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-0x10))))
  {
    object_ptr->u32_10 = *object4;
    FUN_00384f44(((void *) object_ptr) + 0x14, (u32 *) (((u8 *) object4) + 4));
  }
  FUN_0035b2b8(result, object_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return object_ptr;
}

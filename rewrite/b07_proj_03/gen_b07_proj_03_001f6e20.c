/* GT PSP EBOOT 0x001f6e20 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f6e20(Arg0Object_f03062 *object, s32 value2, Arg2Object_9d3597 *value3)
{
  Arg2Object_9d3597 *object_ptr;
  Arg2Object_9d3597 *item_ptr;
  item_ptr = GT_LOAD_P(Arg2Object_9d3597, object->ptr_0);
  object_ptr = ((void *) item_ptr) + (value2 * 0x20);
  if (((GT_LOAD_P(u8, object->ptr_4) - ((u8 *) item_ptr)) >> 5) == 1)
  {
    if (value3 != item_ptr)
    {
      FUN_001601c4(item_ptr, value3);
      item_ptr->u32_10 = value3->u32_10;
    }
  }
  else
    if (object_ptr != value3)
  {
    FUN_001601c4(object_ptr, value3);
    object_ptr->u32_10 = value3->u32_10;
  }
  object->s32_c = -1;
  return;
}

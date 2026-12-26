/* GT PSP EBOOT 0x002046b0 - leaf helper */
#include "p2r9g_b08_00.h"
void p2r9g_p2r9g_b08_00_002046b0(void *value, Arg1Object_9d3597 *value2, void *value3)
{
  Arg1Object_9d3597 *object_ptr;
  Arg1Object_9d3597 *item_ptr;
  void *aux_ptr;
  void *cursor;
  s32 count;
  aux_ptr = value + 0x10c;
  count = FUN_001f68a0(aux_ptr);
  if (((s32) ((__UINTPTR_TYPE__) value3)) < 0)
  {
    if (0 < count)
    {
      cursor = 0;
      do
      {
        item_ptr = (void *) FUN_001f5b34(aux_ptr, cursor);
        cursor = cursor + 1;
        if (value2 != item_ptr)
        {
          FUN_6c6e_001601c4(item_ptr, value2);
          item_ptr->u32_10 = value2->u32_10;
        }
      }
      while (count != (s32) (__INTPTR_TYPE__) cursor);
    }
  }
  else
  {
    if (count <= (s32) (__INTPTR_TYPE__) value3)
    {
      value3 = (void *) (__INTPTR_TYPE__) (count - 1);
    }
    object_ptr = (void *) FUN_001f5b34(aux_ptr, value3);
    if (object_ptr != value2)
    {
      FUN_6c6e_001601c4(object_ptr, value2);
      object_ptr->u32_10 = value2->u32_10;
    }
  }
  FUN_00202ed8(value);
}

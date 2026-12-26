/* GT PSP EBOOT 0x000f5190 - leaf helper */
#include "p2r9s_b03_00.h"
void p2r9s_p2r9s_b03_00_000f5190(u8 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  LocalView_p2r9s_b03_00_000f5190_ptr *object_ptr;
  LocalView_p2r9s_b03_00_000f5190_ptr2 *item_ptr;
  u32 offset;
  s32 delta;
  void *cursor;
  (void) value2;
  (void) value3;
  (void) value4;
  cursor = value + 0x2c;
  offset = 0;
  do
  {
    if ((((s32) offset) < 0) || ((((*((s32 *) (((((s32) offset) >> 5) * 4) + cursor))) >> (offset & 0x1f)) & 1U) == 0))
    {
      item_ptr = (void *) (value + 4);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f5190_ptr, item_ptr->ptr_0);
      delta = 0;
      while (1)
      {
        item_ptr = ((void *) item_ptr) + 4;
        if (object_ptr != 0)
        {
          GT_LOAD_FN(Vcall_000f5190_1, GT_LOAD_P(Vtable_000f5190_ptr, object_ptr->ptr_0)->ptr_44)(object_ptr, offset, delta, value5, value6);
        }
        if ((delta + 1) == 2)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f5190_ptr, item_ptr->ptr_0);
        delta = delta + 1;
      }

    }
    offset = offset + 1;
    value = value + 8;
  }
  while (offset != 4);
  return;
}

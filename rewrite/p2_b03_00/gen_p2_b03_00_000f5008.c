/* GT PSP EBOOT 0x000f5008 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f5008(u8 *value)
{
  LocalView_p2_b03_00_000f5008_ptr *object_ptr;
  LocalView_p2_b03_00_000f5008_ptr2 *item_ptr;
  s32 offset;
  u32 delta;
  void *cursor;
  cursor = value + 0x2c;
  delta = 0;
  do
  {
    if ((((s32) delta) < 0) || ((((*((s32 *) (((((s32) delta) >> 5) * 4) + cursor))) >> (delta & 0x1f)) & 1U) == 0))
    {
      item_ptr = (void *) (value + 4);
      offset = 0;
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5008_ptr, item_ptr->ptr_0);
      while (1)
      {
        offset = offset + 1;
        item_ptr = ((void *) item_ptr) + 4;
        if (object_ptr != 0)
        {
          GT_LOAD_FN(Vcall_000f5008_1, GT_LOAD_P(Vtable_000f5008_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
        }
        if (offset == 2)
          break;
        object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5008_ptr, item_ptr->ptr_0);
      }

    }
    delta = delta + 1;
    value = value + 8;
  }
  while (delta != 4);
  return;
}

/* GT PSP EBOOT 0x000f4ee8 - leaf helper */
#include "p2r5_b03_00.h"
s32 p2r5_p2r5_b03_00_000f4ee8(u8 *value, u32 value2, void *value3, s32 value4)
{
  s32 state;
  void *cursor;
  LocalView_p2r5_b03_00_000f4ee8_ptr *object_ptr;
  LocalView_p2r5_b03_00_000f4ee8_ptr2 *item_ptr;
  s32 offset;
  u32 delta;
  LocalView_p2r5_b03_00_000f4ee8_ptr2 *node_ptr;
  s32 distance;
  cursor = value + 0x2c;
  distance = 0;
  delta = 0;
  do
  {
    if ((((s32) delta) < 0) || ((((*((s32 *) (((((s32) delta) >> 5) * 4) + cursor))) >> (delta & 0x1f)) & 1U) == 0))
    {
      item_ptr = (void *) (value + 4);
      node_ptr = (distance * 4) + value3;
      offset = 0;
      object_ptr = GT_LOAD_P(LocalView_p2r5_b03_00_000f4ee8_ptr, item_ptr->ptr_0);
      while (1)
      {
        offset = offset + 1;
        item_ptr = ((void *) item_ptr) + 4;
        if (object_ptr != 0)
        {
          state = GT_LOAD_FN(Vcall_000f4ee8_1, GT_LOAD_P(Vtable_000f4ee8_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, value2);
          if ((state != 0) && (distance < value4))
          {
            GT_STORE_P(node_ptr->ptr_0 , object_ptr);
            distance = distance + 1;
            node_ptr = ((void *) node_ptr) + 4;
          }
        }
        if (offset == 2)
          break;
        object_ptr = GT_LOAD_P(LocalView_p2r5_b03_00_000f4ee8_ptr, item_ptr->ptr_0);
      }

    }
    delta = delta + 1;
    value = value + 8;
  }
  while (delta != 4);
  return distance;
}

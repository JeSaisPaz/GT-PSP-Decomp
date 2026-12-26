/* GT PSP EBOOT 0x000f4bac - leaf helper */
#include "p2r5_b03_00.h"
s32 p2r5_p2r5_b03_00_000f4bac(u8 *value, void *value2, s32 value3)
{
  u8 word;
  s32 state;
  void *cursor;
  LocalView_p2r5_b03_00_000f4bac_ptr *object_ptr;
  LocalView_p2r5_b03_00_000f4bac_ptr2 *item_ptr;
  s32 offset;
  u32 delta;
  LocalView_p2r5_b03_00_000f4bac_ptr2 *node_ptr;
  s32 distance;
  cursor = value + 0x2c;
  distance = 0;
  delta = 0;
  do
  {
    if ((((s32) delta) < 0) || ((((*((s32 *) (((((s32) delta) >> 5) * 4) + cursor))) >> (delta & 0x1f)) & 1U) == 0))
    {
      node_ptr = (distance * 4) + value2;
      item_ptr = (void *) (value + 4);
      offset = 0;
      object_ptr = GT_LOAD_P(LocalView_p2r5_b03_00_000f4bac_ptr, item_ptr->ptr_0);
      while (1)
      {
        offset = offset + 1;
        item_ptr = ((void *) item_ptr) + 4;
        if ((object_ptr != 0) && ((state = GT_LOAD_FN(Vcall_000f4bac_1, GT_LOAD_P(Vtable_000f4bac_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr), state != 0)))
        {
          word = distance < value3;
          distance = distance + 1;
          if ((value2 != 0) && word)
          {
            GT_STORE_P(node_ptr->ptr_0 , object_ptr);
          }
          node_ptr = ((void *) node_ptr) + 4;
        }
        if (offset == 2)
          break;
        object_ptr = GT_LOAD_P(LocalView_p2r5_b03_00_000f4bac_ptr, item_ptr->ptr_0);
      }

    }
    delta = delta + 1;
    value = value + 8;
  }
  while (delta != 4);
  return distance;
}

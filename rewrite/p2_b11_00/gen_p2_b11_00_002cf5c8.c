/* GT PSP EBOOT 0x002cf5c8 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002cf5c8(Arg0Object_d1d40d *value)
{
  LocalView_p2_b11_00_002cf5c8_tmp *object_ptr;
  s32 offset;
  void *cursor;
  s32 state;
  LocalView_p2_b11_00_002cf5c8_tmp5 *item_ptr;
  s32 delta;
  cursor = ((u8 *) value) - value->s32_4;
  GT_STORE_P(value->ptr_4 , (void *) value);
  if (cursor != 0)
  {
    delta = 0;
    item_ptr = (void *) value;
    do
    {
      GT_STORE_P(item_ptr->ptr_10 , cursor + item_ptr->s32_10);
      state = value->s32_c;
      object_ptr = GT_LOAD_P(LocalView_p2_b11_00_002cf5c8_tmp, value->ptr_10);
      if (state != 0)
      {
        offset = 0;
        do
        {
          offset = offset + 1;
          if (object_ptr->s32_c != 0)
          {
            GT_STORE_P(object_ptr->ptr_c , cursor + object_ptr->s32_c);
          }
          object_ptr = ((void *) object_ptr) + 0x10;
        }
        while (state != offset);
      }
      delta = delta + 1;
      item_ptr = ((void *) item_ptr) + 8;
      value = ((void *) value) + 8;
    }
    while (delta != 2);
  }
  return;
}

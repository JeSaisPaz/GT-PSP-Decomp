/* GT PSP EBOOT 0x003b7c8c - leaf helper */
#include "p2r5_b14_01.h"
u16 *p2r5_p2r5_b14_01_003b7c8c(Arg0Object_966720 *value, u16 *object2)
{
  u16 word;
  LocalView_p2r5_b14_01_003b7c8c_ptr3 *object_ptr;
  u16 *aux_ptr;
  LocalView_p2r5_b14_01_003b7c8c_ptr3 *item_ptr;
  s32 offset;
  s32 state;
  aux_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b14_01_003b7c8c_ptr3, value->ptr_4);
  item_ptr = (LocalView_p2r5_b14_01_003b7c8c_ptr3 *) (((u8 *) object2) + 4);
  object_ptr = (LocalView_p2r5_b14_01_003b7c8c_ptr3 *) (((u8 *) aux_ptr) + (-4));
  if (((void *) item_ptr) != aux_ptr)
  {
    state = (((u8 *) aux_ptr) - ((u8 *) item_ptr)) >> 2;
    object_ptr = (LocalView_p2r5_b14_01_003b7c8c_ptr3 *) (((u8 *) aux_ptr) + (-4));
    if (0 < state)
    {
      offset = 0;
      object_ptr = (void *) object2;
      do
      {
        word = item_ptr->u16_2;
        offset = offset + 1;
        object_ptr->u16_0 = item_ptr->u16_0;
        item_ptr = ((void *) item_ptr) + 4;
        object_ptr->u16_2 = word;
        object_ptr = ((void *) object_ptr) + 4;
      }
      while (state != offset);
      object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b14_01_003b7c8c_ptr3, value->ptr_4)) + (-4));
    }
  }
  GT_STORE_P(value->ptr_4 , object_ptr);
  return object2;
}

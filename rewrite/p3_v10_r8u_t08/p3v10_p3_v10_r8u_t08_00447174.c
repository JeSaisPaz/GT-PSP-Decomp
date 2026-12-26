/* GT PSP EBOOT 0x00447174 - leaf helper */
#include "p3_v10_r8u_t08.h"
u16 *p3v10_p3_v10_r8u_t08_00447174(Arg0Object_e295ef *value, u16 *object2, u16 *object3)
{
  Frame_00447174 frame;
  u16 word;
  LocalView_p3_v10_r8u_t08_00447174_ptr2 *object_ptr;
  LocalView_p3_v10_r8u_t08_00447174_ptr2 *item_ptr;
  s32 offset;
  s32 state;
  state = ((((u8 *) GT_LOAD_P(void, value->ptr_4)) - ((u8 *) object3))) >> 2;
  object_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    item_ptr = (void *) object3;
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
  }
  FUN_00447164(object_ptr, GT_LOAD_P(void, value->ptr_4), frame.slot_20);
  GT_STORE_P(value->ptr_4 , ((u8 *) GT_LOAD_P(void, value->ptr_4)) - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU));
  return object2;
}

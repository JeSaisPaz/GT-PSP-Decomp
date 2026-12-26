/* GT PSP EBOOT 0x003b76f8 - leaf helper */
#include "p2r9g_b14_01.h"
u16 *p2r9g_p2r9g_b14_01_003b76f8(Arg0Object_e295ef *value, u16 *object2, u16 *object3)
{
  Frame_003b76f8 frame;
  u16 word;
  LocalView_p2r9g_b14_01_003b76f8_ptr2 *object_ptr;
  LocalView_p2r9g_b14_01_003b76f8_ptr2 *item_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 2;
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
  FUN_003b76e8(object_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU);
  return object2;
}

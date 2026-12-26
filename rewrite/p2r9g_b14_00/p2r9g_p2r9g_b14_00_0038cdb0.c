/* GT PSP EBOOT 0x0038cdb0 - leaf helper */
#include "p2r9g_b14_00.h"
u32 *p2r9g_p2r9g_b14_00_0038cdb0(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_0038cdb0 frame;
  u32 word;
  LocalView_p2r9g_b14_00_0038cdb0_ptr2 *object_ptr;
  LocalView_p2r9g_b14_00_0038cdb0_ptr2 *item_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 3;
  object_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    item_ptr = (void *) object3;
    do
    {
      word = item_ptr->u32_4;
      offset = offset + 1;
      object_ptr->u32_0 = item_ptr->u32_0;
      item_ptr = ((void *) item_ptr) + 8;
      object_ptr->u32_4 = word;
      object_ptr = ((void *) object_ptr) + 8;
    }
    while (state != offset);
  }
  FUN_0038cda0(object_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffff8U);
  return object2;
}

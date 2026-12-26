/* GT PSP EBOOT 0x003ed080 - leaf helper */
#include "p2r9g_b15_00.h"
u32 *p2r9g_p2r9g_b15_00_003ed080(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_003ed080 frame;
  u32 *aux_ptr;
  s32 state;
  u32 *temp_ptr;
  LocalView_p2r9g_b15_00_003ed080_ptr3 *object_ptr;
  s32 offset;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 3;
  object_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    temp_ptr = object3;
    do
    {
      offset = offset + 1;
      object_ptr->u32_0 = *temp_ptr;
      aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 8);
      object_ptr->u32_4 = *aux_ptr;
      object_ptr = ((void *) object_ptr) + 8;
    }
    while (state != offset);
  }
  FUN_003ed070(object_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffff8U);
  return object2;
}

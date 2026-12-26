/* GT PSP EBOOT 0x003d9ad8 - leaf helper */
#include "p2r9g_b15_00.h"
u8 *p2r9g_p2r9g_b15_00_003d9ad8(Arg0Object_e295ef *value, u8 *object2, u8 *object3)
{
  Frame_003d9ad8 frame;
  u8 *aux_ptr;
  LocalView_p2r9g_b15_00_003d9ad8_ptr2 *object_ptr;
  u8 *temp_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 1;
  object_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    temp_ptr = object3;
    do
    {
      offset = offset + 1;
      object_ptr->u8_0 = *temp_ptr;
      aux_ptr = temp_ptr + 1;
      temp_ptr = temp_ptr + 2;
      object_ptr->u8_1 = *aux_ptr;
      object_ptr = ((void *) object_ptr) + 2;
    }
    while (state != offset);
  }
  FUN_00388f98(object_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((object3 - object2) & 0xfffffffeU);
  return object2;
}

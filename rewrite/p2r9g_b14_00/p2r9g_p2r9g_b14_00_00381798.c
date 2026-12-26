/* GT PSP EBOOT 0x00381798 - leaf helper */
#include "p2r9g_b14_00.h"
u32 *p2r9g_p2r9g_b14_00_00381798(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_00381798 frame;
  u32 *aux_ptr;
  u32 *temp_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 2;
  temp_ptr = object2;
  if (0 < state)
  {
    offset = 0;
    aux_ptr = object3;
    do
    {
      offset = offset + 1;
      if (aux_ptr != temp_ptr)
      {
        FUN_00257ad8(temp_ptr, *aux_ptr);
      }
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
    }
    while (offset != state);
  }
  FUN_00381754(temp_ptr, value->u32_4, frame.slot_40);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU);
  return object2;
}

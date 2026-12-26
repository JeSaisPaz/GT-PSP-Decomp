/* GT PSP EBOOT 0x003fe8f0 - leaf helper */
#include "p2r9g_b15_01.h"
u32 *p2r9g_p2r9g_b15_01_003fe8f0(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_003fe8f0 frame;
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
  FUN_003fe6b8(temp_ptr, value->u32_4, frame.slot_40);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU);
  return object2;
}

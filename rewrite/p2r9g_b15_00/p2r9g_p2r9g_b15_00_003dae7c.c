/* GT PSP EBOOT 0x003dae7c - leaf helper */
#include "p2r9g_b15_00.h"
u32 *p2r9g_p2r9g_b15_00_003dae7c(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_003dae7c frame;
  s32 state;
  u32 *aux_ptr;
  u32 *temp_ptr;
  s32 offset;
  state = ((s32) ((u32) ((value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 2) * 0xb6db6db7u));
  aux_ptr = object2;
  if (0 < state)
  {
    offset = 0;
    temp_ptr = object3;
    do
    {
      *aux_ptr = *temp_ptr;
      FUN_003d9fdc((u32 *) (((u8 *) aux_ptr) + 4), (u32 *) (((u8 *) temp_ptr) + 4));
      offset = offset + 1;
      FUN_003dac3c((u32 *) (((u8 *) aux_ptr) + 16), (u32 *) (((u8 *) temp_ptr) + 16));
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 28);
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 28);
    }
    while (state != offset);
  }
  FUN_003d9cc8(aux_ptr, value->u32_4, frame.slot_40);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU);
  return object2;
}

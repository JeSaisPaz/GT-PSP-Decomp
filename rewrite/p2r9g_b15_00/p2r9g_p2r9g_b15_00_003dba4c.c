/* GT PSP EBOOT 0x003dba4c - leaf helper */
#include "p2r9g_b15_00.h"
u16 *p2r9g_p2r9g_b15_00_003dba4c(Arg0Object_e295ef *value, u16 *object2, u16 *object3)
{
  Frame_003dba4c frame;
  u16 *aux_ptr;
  u16 *temp_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 4;
  temp_ptr = object2;
  if (0 < state)
  {
    offset = 0;
    aux_ptr = object3;
    do
    {
      *temp_ptr = *aux_ptr;
      offset = offset + 1;
      FUN_003db848((u16 *) (((u8 *) temp_ptr) + 4), (u16 *) (((u8 *) aux_ptr) + 4));
      aux_ptr = (u16 *) (((u8 *) aux_ptr) + 16);
      temp_ptr = (u16 *) (((u8 *) temp_ptr) + 16);
    }
    while (state != offset);
  }
  FUN_003d9c68(temp_ptr, value->u32_4, frame.slot_40);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffff0U);
  return object2;
}

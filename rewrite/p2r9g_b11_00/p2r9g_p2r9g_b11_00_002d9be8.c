/* GT PSP EBOOT 0x002d9be8 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002d9be8(void *value, u8 *object2)
{
  s8 offset;
  u8 *cursor;
  u32 state;
  u8 word;
  u8 *aux_ptr;
  u8 *temp_ptr;
  s32 delta;
  s32 index;
  state = (u32) (*object2);
  if (0x80 < state)
  {
    do
    {
      aux_ptr = object2 + 1;
      temp_ptr = aux_ptr;
      if ((state & 0x7f) == 4)
      {
        word = *aux_ptr;
        if ((-1) < ((s8) word))
        {
          for (temp_ptr = object2 + 2; word = *temp_ptr, (-1) < ((s8) word); temp_ptr = temp_ptr + 1)
          {
          }

        }
      }
      else
      {
        word = *aux_ptr;
        aux_ptr = 0;
        while ((-1) < ((s8) word))
        {
          temp_ptr = temp_ptr + 1;
          aux_ptr = (u8 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) aux_ptr)) << 7) | ((u32) word)));
          word = *temp_ptr;
        }

      }
      index = (state & 0x7f) * 2;
      delta = (s32) ((s8) gen_arru8_004dbb84[index]);
      offset = gen_arru8_004dbb85[index];
      if ((-1) < delta)
      {
        cursor = (delta * 4) + value;
        *((u32 *) (cursor + (-4))) = (*((u32 *) (cursor + (-4)))) | (1 << (((s32) offset) & 0x1fU));
        GT_STORE_P(*((GT_PTR32(u8) *) (((delta + offset) * 4) + value)), aux_ptr);
        word = *temp_ptr;
      }
      state = (u32) word;
      object2 = temp_ptr;
    }
    while (0x80 < state);
  }
  return;
}

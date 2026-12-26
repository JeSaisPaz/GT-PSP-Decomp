/* GT PSP EBOOT 0x002e5798 - leaf helper */
#include "gen_bulk2_2c_e.h"

s32 gen_2c_e_002e5798(GenObj_2c_e_arg0_570bc0 *object, s32 value2)
{
  s16 word;
  s32 offset;
  s32 state;
  GenObj_2c_e_002e5798_ptr *entry;
  s32 offset2;
  s32 offset3;
  s32 state2;
  s32 state3;
  offset3 = object->f_0;
  state3 = object->f_4;
  offset2 = 0;
  offset = object->f_c;
  if (0 < object->f_8)
  {
    do
    {
      entry = GT_LOAD_P(void, gen_ptr_0053ca3c) + (offset * 0x38);
      offset = offset + 1;
      offset2 = offset2 + 1;
      if (state3 < offset)
      {
        offset = offset3;
      }
      if ((entry->f_4 & 1) == 0)
      {
        return entry->f_0;
      }
    }
    while (offset2 < object->f_8);
  }
  if (value2 < 0)
  {
    offset = -1;
    offset2 = -1;
    if (offset3 <= state3)
    {
      entry = (offset3 * 0x38) + GT_LOAD_P(void, gen_ptr_0053ca3c);
      word = entry->f_6;
      while (1)
      {
        state2 = (s32) word;
        offset3 = offset3 + 1;
        if ((value2 < state2) && ((offset2 < 0) || (offset < state2)))
        {
          offset2 = entry->f_0;
          offset = state2;
        }
        if (state3 < offset3)
          break;
        word = entry->f_3e;
        entry = ((void *) entry) + 0x38;
      }

      if ((-1) < offset2)
      {
        return offset2;
      }
    }
    return -1;
  }
  state2 = -1;
  offset2 = -1;
  offset = -1;
  if (offset3 <= state3)
  {
    entry = (offset3 * 0x38) + GT_LOAD_P(void, gen_ptr_0053ca3c);
    do
    {
      state = (s32) entry->f_6;
      if (value2 <= state)
      {
        if (offset2 < 0)
        {
          state = entry->f_c;
        }
        else
          if (state2 < state)
        {
          state = entry->f_c;
        }
        else
          if ((state2 != state) || ((state = entry->f_c, state <= offset)))
          goto label_1;
        offset2 = entry->f_0;
        state2 = (s32) entry->f_6;
        offset = state;
      }
      label_1:
      offset3 = offset3 + 1;

      entry = ((void *) entry) + 0x38;
    }
    while (offset3 <= state3);
    if ((-1) < offset2)
    {
      return offset2;
    }
  }
  return -1;
}

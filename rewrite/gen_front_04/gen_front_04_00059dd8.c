/* GT PSP EBOOT 0x00059dd8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_04_00059dd8_ptr *gen_front_04_00059dd8(u8 *value, u32 value2, s32 value3, s32 value4)
{
  u8 word;
  s16 state;
  GenObj_front_04_00059dd8_ptr *entry;
  s32 offset;
  s32 *handle;
  s16 state2;
  s16 state3;
  s32 *handle2;
  (void) value2;
  handle = 0;
  handle2 = 0;
  state2 = 0;
  state3 = 0;
  word = 0;
  offset = 0;
  entry = (void *) (value + 0x3e90);
  do
  {
    if (entry->f_0 == value3)
    {
      if (entry->f_4 == value4)
      {
        word = 0;
        goto label_1;
      }
      state = entry->f_a;
    }
    else
    {
      state = entry->f_a;
    }
    if (state2 < state)
    {
      word = 1;
      handle = (void *) entry;
      state2 = state;
    }
    else
      if (state3 <= state)
    {
      handle2 = (void *) entry;
      state3 = state;
    }
    offset = offset + 0x18;
    entry = (void *) ((value + 0x3e90) + offset);
  }
  while (offset != 0xc0);
  if (handle == 0)
  {
    word = 1;
    entry = (void *) handle2;
    label_1:
    entry->f_0 = value3;

  }
  else
  {
    *handle = value3;
    entry = (void *) handle;
  }
  entry->f_4 = value4;
  entry->f_a_u16 = 0;
  if (word)
  {
    entry->f_10 = 0;
    entry->f_12 = 0;
    entry->f_c = 0;
  }
  return entry;
}

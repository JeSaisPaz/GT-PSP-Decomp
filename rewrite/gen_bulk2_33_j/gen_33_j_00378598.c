/* GT PSP EBOOT 0x00378598 - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_00378598(u8 *object, u8 *object2, s32 value3)
{
  s32 index;
  s32 state;
  s32 index2;
  s32 state2;
  u32 index3;
  u32 index4;
  s32 offset;
  u8 word;
  u8 word2;
  if (value3 == 0)
  {
    return 0;
  }
  if (value3 == 0)
  {
    index3 = (u32) (*object);
    index4 = (u32) (*object2);
    if ((gen_arru8_00492bd9[index3] & 1) != 0)
    {
      index3 = index3 + 0x20;
    }
    if ((gen_arru8_00492bd9[index4] & 1) != 0)
    {
      index4 = index4 + 0x20;
    }
    return index3 - index4;
  }
  offset = 0;
  word2 = *object;
  while (1)
  {
    word = *object2;
    index2 = (s32) ((s8) word2);
    index = (s32) ((s8) word);
    state2 = index2;
    if ((gen_arru8_00492bd9[index2] & 1) != 0)
    {
      state2 = index2 + 0x20;
    }
    state = index;
    if ((gen_arru8_00492bd9[index] & 1) != 0)
    {
      state = index + 0x20;
    }
    object = ((void *) object) + 1;
    object2 = ((void *) object2) + 1;
    if (state2 != state)
      goto label_1;
    if (offset == (value3 + (-1)))
      break;
    offset = offset + 1;
    if (index2 == 0)
      goto label_1;
    index4 = (u32) word2;
    if (index == 0)
      goto label_2;
    word2 = *object;
    if (value3 == offset)
    {
      word = *object2;
      label_1:
      index4 = (u32) word2;

      label_2:
      index3 = (u32) word;

      if ((gen_arru8_00492bd9[index4] & 1) != 0)
      {
        index4 = index4 + 0x20;
      }
      if ((gen_arru8_00492bd9[index3] & 1) != 0)
      {
        index3 = index3 + 0x20;
      }
      return index4 - index3;
    }
  }

  index4 = (u32) word2;
  goto label_2;
}

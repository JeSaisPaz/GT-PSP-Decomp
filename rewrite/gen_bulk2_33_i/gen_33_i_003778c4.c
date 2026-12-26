/* GT PSP EBOOT 0x003778c4 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_003778c4(u8 *object, u8 *object2)
{
  u32 index;
  s32 state;
  s32 index2;
  u32 index3;
  s32 index4;
  u8 word;
  u8 word2;
  word2 = *object;
  index4 = (s32) ((s8) word2);
  if (index4 == 0)
  {
    index = (u32) (*object2);
    index3 = (u32) word2;
    if ((gen_arru8_00492bd9[index3] & 1) != 0)
    {
      index3 = index3 + 0x20;
    }
    if ((gen_arru8_00492bd9[index] & 1) != 0)
    {
      index = index + 0x20;
    }
    return index3 - index;
  }
  word = *object2;
  do
  {
    index2 = (s32) ((s8) word);
    state = index4 + 0x20;
    if ((gen_arru8_00492bd9[index4] & 1) == 0)
    {
      state = index4;
    }
    if ((gen_arru8_00492bd9[index2] & 1) != 0)
    {
      index2 = index2 + 0x20;
    }
    object = ((void *) object) + 1;
    object2 = ((void *) object2) + 1;
    if (state != index2)
      break;
    word2 = *object;
    index4 = (s32) ((s8) word2);
    word = *object2;
  }
  while (index4 != 0);
  index3 = (u32) word2;
  index = (u32) word;
  if ((gen_arru8_00492bd9[index3] & 1) != 0)
  {
    index3 = index3 + 0x20;
  }
  if ((gen_arru8_00492bd9[index] & 1) != 0)
  {
    index = index + 0x20;
  }
  return index3 - index;
}

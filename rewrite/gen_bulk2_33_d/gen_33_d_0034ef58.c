/* GT PSP EBOOT 0x0034ef58 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_0034ef58(GenObj_33_d_arg0_840626 *value, s32 value2)
{
  GenFrame_0034ef58 frame;
  u32 *handle;
  u32 word;
  u32 offset;
  u32 word2;
  u32 offset2;
  u32 *handle2;
  u32 *handle3;
  u32 offset3;
  handle = frame.f_20;
  frame.f_20[6] = gen_data_004915fc;
  handle2 = ((void *) GT_LOAD_P(void, value->f_10)) + value2;
  frame.f_20[0] = gen_data_004915e4;
  frame.f_20[1] = gen_data_004915e8;
  frame.f_20[2] = gen_data_004915ec;
  frame.f_20[3] = gen_data_004915f0;
  frame.f_20[4] = gen_data_004915f4;
  frame.f_20[5] = gen_data_004915f8;
  frame.f_20[7] = gen_data_00491600;
  word2 = *handle2;
  offset2 = word2 >> 0x18;
  offset3 = 0;
  if (offset2 != 0xb)
  {
    word = word2;
    offset = offset2;
    handle3 = handle2;
    do
    {
      if ((offset - 0xa0) < 8)
      {
        frame.f_20[(s32) (offset - 0xa0)] = frame.f_20[(s32) (offset - 0xa0)] | (word & 0xffffff);
      }
      else
        if ((offset - 0xa8) < 8)
      {
        frame.f_20[(s32) (offset - 0xa8)] = frame.f_20[(s32) (offset - 0xa8)] | ((word & 0xff0000) << 8);
      }
      else
        if (offset == 0xb0)
      {
        offset3 = offset3 | (word & 0xffffff);
      }
      else
        if (offset == 0xb1)
      {
        offset3 = offset3 | ((word & 0xff0000) << 8);
      }
      handle3 = ((void *) handle3) + 4;
      word = *handle3;
      offset = word >> 0x18;
    }
    while (offset != 0xb);
  }
  while (1)
  {
    *handle = frame.f_20[0] + value2;
    handle = ((void *) handle) + 4;
    if (handle == (frame.f_20 + 8))
      break;
    frame.f_20[0] = *handle;
  }

  if (offset2 != 0xb)
  {
    do
    {
      if ((offset2 - 0xa0) < 8)
      {
        *handle2 = (word2 & 0xff000000) | (frame.f_20[(s32) (offset2 - 0xa0)] & 0xffffff);
      }
      else
        if ((offset2 - 0xa8) < 8)
      {
        *handle2 = (word2 & 0xff00ffff) | ((frame.f_20[(s32) (offset2 - 0xa8)] >> 8) & 0xff0000);
      }
      else
        if (offset2 == 0xb0)
      {
        *handle2 = (word2 & 0xff000000) | ((offset3 + value2) & 0xffffff);
      }
      else
        if (offset2 == 0xb1)
      {
        *handle2 = (word2 & 0xff00ffff) | (((offset3 + value2) >> 8) & 0xff0000);
      }
      handle2 = ((void *) handle2) + 4;
      word2 = *handle2;
      offset2 = word2 >> 0x18;
    }
    while (offset2 != 0xb);
  }
  return;
}

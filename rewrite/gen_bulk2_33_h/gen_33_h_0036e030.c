/* GT PSP EBOOT 0x0036e030 - leaf helper */
#include "gen_bulk2_33_h.h"

s64 gen_33_h_0036e030(GenObj_33_h_arg0_9f7653 *object)
{
  u32 offset;
  u32 offset2;
  u32 state;
  u32 offset3;
  u32 offset4;
  u32 offset5;
  u32 word;
  u32 word2;
  offset2 = object->f_0;
  offset4 = object->f_10;
  offset5 = object->f_14;
  word2 = object->f_4;
  if (offset2 < 2)
  {
    return (((u64) (((offset5 & 0xfffff) | 0x7ff7ffff) | (word2 << 0x1f))) << 32) | ((u32) 0xffffffff);
  }
  if (offset2 == 4)
  {
    label_1:
    return ((u64) ((word2 << 0x1f) | 0x7ff00000)) << 0x20;

  }
  if ((offset2 == 2) || ((offset4 == 0) && (offset5 == 0)))
  {
    return ((u64) (word2 << 0x1f)) << 0x20;
  }
  offset2 = object->f_8;
  if ((-0x3ff) < ((s32) offset2))
  {
    if (0x3ff < ((s32) offset2))
      goto label_1;
    offset3 = offset2 + 0x3ff;
    if ((offset4 & 0xff) == 0x80)
    {
      if ((offset4 & 0x100) == 0)
        goto label_2;
      offset = offset4 + 0x80;
    }
    else
    {
      offset = offset4 + 0x7f;
    }
    offset5 = (offset < offset4) + offset5;
    offset4 = offset;
    label_2:
    if (offset5 < 0x20000000)
    {
      offset2 = offset5 >> 8;
      offset = offset5;
    }
    else
    {
      offset4 = (offset5 << 0x1f) | (offset4 >> 1);
      offset = offset5 >> 1;
      offset3 = offset2 + 0x400;
      offset2 = offset5 >> 9;
    }

    return (((u64) (((offset2 & 0xfffff) | ((offset3 & 0x7ff) << 0x14)) | (word2 << 0x1f))) << 32) | ((u32) ((offset << 0x18) | (offset4 >> 8)));
  }
  word = (-offset2) - 0x3fe;
  offset2 = 0;
  offset3 = 0;
  offset = 0;
  if (((s32) word) < 0x39)
  {
    state = word & 0x20;
    offset3 = 1 << (word & 0x1f);
    offset = offset3;
    offset2 = 0;
    if (state != 0)
    {
      offset = 0;
      offset2 = offset3;
    }
    offset3 = offset5 >> (word & 0x1f);
    word = ((offset5 << 1) << ((~word) & 0x1f)) | (offset4 >> (word & 0x1f));
    if (state != 0)
    {
      word = offset3;
    }
    if (state != 0)
    {
      offset3 = 0;
    }
    offset = (u32) (((offset4 & (offset - 1)) != 0) || ((offset5 & (((u32) ((offset - 1) < offset)) + (offset2 - 1))) != 0));
    offset2 = word | offset;
    offset = (word & 0xff) | offset;
  }
  offset4 = offset2 + 0x7f;
  if (offset == 0x80)
  {
    if ((offset2 & 0x100) == 0)
      goto label_3;
    offset4 = offset2 + 0x80;
  }
  offset3 = (offset4 < offset2) + offset3;
  offset2 = offset4;
  label_3:
  return (((u64) ((((offset3 >> 8) & 0xfffff) | (((u32) (0xfffffff < offset3)) << 0x14)) | (word2 << 0x1f))) << 32) | ((u32) ((offset3 << 0x18) | (offset2 >> 8)));

}

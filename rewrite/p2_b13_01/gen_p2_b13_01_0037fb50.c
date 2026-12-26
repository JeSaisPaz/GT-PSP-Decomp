/* GT PSP EBOOT 0x0037fb50 - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_0037fb50(Arg2Object_b8be24 *object, Arg1Object_1cc627 *object2, Arg2Object_b8be24 *object3)
{
  s8 word;
  s8 value;
  u8 state;
  s32 index;
  s32 status;
  u8 data_word;
  s32 offset;
  s32 count;
  u32 delta;
  state = object2->u8_1;
  index = ((s32) ((u32) object2->u8_0)) >> 4;
  delta = object2->u8_0 & 0xf;
  word = gen_arru8_004b2a95[index];
  value = gen_arru8_004b2a90[index];
  status = (s32) object3->s16_0;
  index = (s32) object3->s16_2;
  count = 2;
  data_word = 7;
  if (state != 7)
  {
    offset = 0xd;
    do
    {
      data_word = ((u32 *) object2)[count];
      offset = offset + (-1);
      count = count + 1;
      index = ((((((s32) ((s8) data_word)) << 0x1c) >> (delta + 10)) + (index * word)) + (status * value)) >> 6;
      if (index < (-0x8000))
      {
        index = -0x8000;
      }
      if (0x7fff < index)
      {
        index = 0x7fff;
      }
      object->s16_0 = (s16) index;
      status = ((s32) ((((((s32) ((s8) data_word)) & 0xfffffff0U) << ((0xe - delta) & 0x1f)) + (status * word)) + (index * value))) >> 6;
      if (status < (-0x8000))
      {
        status = -0x8000;
      }
      if (0x7fff < status)
      {
        status = 0x7fff;
      }
      object->s16_2 = (s16) status;
      object = ((void *) object) + 4;
    }
    while ((-1) < offset);
    object3->s16_2 = (s16) index;
    object3->s16_0 = (s16) status;
    data_word = state;
  }
  return (u8) (data_word);
}

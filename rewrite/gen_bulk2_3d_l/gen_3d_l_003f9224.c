/* GT PSP EBOOT 0x003f9224 - leaf helper */
#include "gen_bulk2_3d_l.h"

s32 gen_3d_l_003f9224(GenObj_3d_l_arg0_9eba0d *object, u32 value2_word, u32 value3)
{
  s8 value2 = (s8) value2_word;
  s8 *handle;
  s32 offset;
  u32 offset2;
  u8 *cursor;
  s32 offset3;
  s32 offset4;
  offset = *((s32 *) (((void *) GT_LOAD_P(void, object->f_0)) + (-0xc)));
  if (offset == 0)
  {
    label_1:
    offset = -1;

  }
  else
  {
    offset2 = offset - 1;
    if (value3 < offset2)
    {
      offset2 = value3;
    }
    offset4 = offset2 + 1;
    cursor = ((void *) GT_LOAD_P(void, object->f_0)) + offset4;
    offset3 = 0;
    offset = offset4;
    do
    {
      offset = offset + (-1);
      if (offset4 == offset3)
        goto label_1;
      handle = (void *) (cursor + (-1));
      offset3 = offset3 + 1;
      cursor = cursor + (-1);
    }
    while ((*handle) != value2);
  }
  return offset;
}

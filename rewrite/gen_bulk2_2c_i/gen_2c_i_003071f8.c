/* GT PSP EBOOT 0x003071f8 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_003071f8(GenObj_2c_i_arg0_3effcb *object, s32 value2)
{
  u8 word;
  u32 word2;
  u32 state;
  u32 *cursor;
  s32 offset;
  state = object->f_0;
  if (((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)) == 0x33627067)
  {
    state = object->f_4;
    offset = 0;
    state = value2 - ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18));
    object->f_4 = (((state * 0x1000000) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18);
    cursor = ((void *) object) + 0x20;
    if (state != 0)
    {
      while (1)
      {
        word2 = object->f_c;
        word = ((s32) ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18))) <= offset;
        offset = offset + 1;
        if (word)
          break;
        gen_callee_003071d8(cursor, state);
        cursor = cursor + 4;
      }

    }
  }
  return;
}

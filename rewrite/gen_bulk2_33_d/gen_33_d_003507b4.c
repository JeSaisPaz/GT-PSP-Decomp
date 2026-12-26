/* GT PSP EBOOT 0x003507b4 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_003507b4(GenObj_33_d_arg0_729675 *object)
{
  float word;
  s32 word2;
  s32 *handle;
  s32 offset;
  word = gen_data_004b219c;
  handle = ((void *) object) + 0x18;
  object->f_c = gen_data_004b219c;
  offset = 0xc0;
  object->f_0 = 0;
  object->f_8 = word;
  object->f_10 = 0;
  object->f_14 = 0;
  do
  {
    word2 = offset << 0x18;
    offset = offset + 1;
    *handle = word2;
    handle = ((void *) handle) + 4;
  }
  while (offset != 0xcb);
  object->f_2d = 0xff;
  object->f_25 = 1;
  return;
}

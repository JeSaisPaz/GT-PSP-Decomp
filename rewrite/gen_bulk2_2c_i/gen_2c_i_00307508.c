/* GT PSP EBOOT 0x00307508 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_00307508(GenObj_2c_i_arg0_8c1e43 *value)
{
  u8 word;
  u32 word2;
  u32 result;
  GenObj_2c_i_00307508_tmp3 *entry;
  s32 offset;
  offset = 0;
  entry = ((void *) value) + 0x20;
  result = value->f_c;
  while (word = offset < ((s32) ((((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18))), offset = offset + 1, word)
  {
    word2 = entry->f_c;
    if (((((word2 & 0xff) == 0) && (((word2 >> 8) & 0xff) == 0)) && (((word2 >> 0x10) & 0xff) == 0)) && ((word2 >> 0x18) == 0))
    {
      result = entry->f_4;
      word2 = entry->f_8;
      entry->f_c = (((result & 0xff000000) | (((result >> 0x10) & 0xff) << 0x10)) | (((result >> 8) & 0xff) << 8)) | (result & 0xff);
      result = gen_callee_003274d8(0x10, (((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18)) + 0xf) & 0xfffffff0);
      entry->f_4 = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
      result = value->f_c;
    }
    entry = ((void *) entry) + 0x10;
  }

  return;
}

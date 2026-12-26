/* GT PSP EBOOT 0x0030759c - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_0030759c(GenObj_2c_i_arg0_8c1e43 *value)
{
  u8 word;
  u32 word2;
  u32 word3;
  GenObj_2c_i_0030759c_tmp3 *entry;
  s32 offset;
  offset = 0;
  entry = ((void *) value) + 0x20;
  word3 = value->f_c;
  while (word = offset < ((s32) ((((word3 << 0x18) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18))), offset = offset + 1, word)
  {
    word2 = entry->f_c;
    if (((((word2 & 0xff) == 0) && (((word2 >> 8) & 0xff) == 0)) && (((word2 >> 0x10) & 0xff) == 0)) && ((word2 >> 0x18) == 0))
    {
      entry = ((void *) entry) + 0x10;
    }
    else
    {
      word3 = entry->f_4;
      gen_callee_00331254((((word3 << 0x18) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18));
      word3 = entry->f_c;
      entry->f_c = 0;
      entry->f_4 = (((word3 & 0xff000000) | (((word3 >> 0x10) & 0xff) << 0x10)) | (((word3 >> 8) & 0xff) << 8)) | (word3 & 0xff);
      word3 = value->f_c;
      entry = ((void *) entry) + 0x10;
    }
  }

  return;
}

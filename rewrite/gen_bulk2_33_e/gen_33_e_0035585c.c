/* GT PSP EBOOT 0x0035585c - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_0035585c(GenObj_33_e_arg0_855a8c *value)
{
  u32 word;
  u32 word2;
  GenObj_33_e_0035585c_tmp3 *entry;
  GenObj_33_e_0035585c_ptr *entry2;
  u32 *handle;
  s32 offset;
  u32 offset2;
  u32 offset3;
  u32 offset4;
  u32 offset5;
  s32 offset6;
  s32 word3;
  u32 offset7;
  u32 offset8;
  offset = 0;
  offset8 = 0x5f000000;
  entry = ((void *) value) + 0x190;
  offset7 = 0x65000000;
  offset6 = 0x6f;
  offset3 = 0x64000000;
  offset5 = 0x71000000;
  offset2 = 0x63000000;
  offset4 = 0x70000000;
  entry2 = GT_LOAD_P(GenObj_33_e_0035585c_ptr, value->f_5c);
  do
  {
    offset = offset + 1;
    if (entry->f_32 != '\0')
    {
      handle = &entry2->f_c;
      word3 = 0;
      if (entry->f_33 != '\0')
      {
        word = entry->f_1c;
        word2 = entry->f_20;
        entry->f_33_u8 = 0;
        entry2->f_0 = offset2 | (entry->f_18 >> 8);
        entry2->f_4 = offset3 | (word >> 8);
        entry2->f_8 = offset7 | (word2 >> 8);
        if (entry->f_30 != '\0')
        {
          word = entry->f_28;
          word2 = entry->f_2c;
          entry2->f_c = (offset6 << 0x18) | (entry->f_24 >> 8);
          word3 = 2;
          entry2->f_10 = offset4 | (word >> 8);
          handle = ((void *) entry2) + 0x18;
          entry2->f_14 = offset5 | (word2 >> 8);
          if (((u8) entry->f_31) == '\0')
          {
            word3 = 1;
          }
        }
        entry2 = ((void *) handle) + 4;
        *handle = (offset8 | (word3 << 8)) | 1;
      }
    }
    offset6 = offset6 + 3;
    offset2 = offset2 + 0x3000000;
    offset3 = offset3 + 0x3000000;
    offset7 = offset7 + 0x3000000;
    offset4 = offset4 + 0x3000000;
    offset5 = offset5 + 0x3000000;
    entry = (void *) (&entry->f_28);
    offset8 = offset8 + 0x1000000;
  }
  while (offset != 4);
  GT_STORE_P(value->f_5c , entry2);
  return;
}

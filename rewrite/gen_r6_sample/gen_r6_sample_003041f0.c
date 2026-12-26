/* GT PSP EBOOT 0x003041f0 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_003041f0(void *value, s32 value2)
{
  u32 word;
  u32 word2;
  GenObj_r6_sample_003041f0_tmp3 *entry;
  GenObj_r6_sample_003041f0_tmp3 *entry2;
  s32 offset;
  s32 offset2;
  if (0 < value2)
  {
    offset2 = 0;
    entry2 = value;
    do
    {
      offset = 0;
      entry = value;
      do
      {
        word2 = entry->f_6c;
        word = entry2->f_6c;
        offset = offset + 1;
        if ((word & 0x3ff000) == (word2 & 0x3ff000))
        {
          gen_callee2_003b7ec4(((void *) entry2) + 0x30, entry);
          gen_callee2_003b7ec4(((void *) entry2) + 0x3c, ((void *) entry) + 0xc);
          word2 = entry->f_6c;
          word = entry2->f_6c;
        }
        if (((word & 0x3fffff) >> 0xc) == (word2 >> 0x16))
        {
          gen_callee2_003b7ec4(((void *) entry2) + 0x30, ((void *) entry) + 0x18);
          gen_callee3_003b7ec4(((void *) entry2) + 0x3c, ((void *) entry) + 0x24);
          word2 = entry->f_6c;
          word = entry2->f_6c;
        }
        if ((word >> 0x16) == ((word2 & 0x3fffff) >> 0xc))
        {
          gen_callee4_003b7ec4(((void *) entry2) + 0x48, entry);
          gen_callee_003b7ec4(((void *) entry2) + 0x54, ((void *) entry) + 0xc);
          word2 = entry->f_6c;
          word = entry2->f_6c;
        }
        if ((word & 0xffc00000) == (word2 & 0xffc00000))
        {
          gen_callee_003b7ec4(((void *) entry2) + 0x48, ((void *) entry) + 0x18);
          gen_callee_003b7ec4(((void *) entry2) + 0x54, ((void *) entry) + 0x24);
        }
        entry = ((void *) entry) + 0x70;
      }
      while (value2 != offset);
      offset2 = offset2 + 1;
      entry2 = ((void *) entry2) + 0x70;
    }
    while (value2 != offset2);
  }
  return;
}

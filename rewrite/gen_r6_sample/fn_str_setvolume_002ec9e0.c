/* GT PSP EBOOT 0x002ec9e0 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_setvolume_002ec9e0(u32 value, s32 value2, s32 value3)
{
  GenObj_r6_sample_002ec9e0_tmp *entry;
  s32 state;
  s32 word;
  s32 word2;
  entry = gen_callee_002ebd90(value, gen_str_0048e358);
  if (entry != 0)
  {
    state = gen_callee_002ebcf0(entry);
    if (value3 < 0x81)
    {
      word2 = value3;
    }
    else
    {
      word2 = 0x80;
    }
    if (value2 < 0x81)
    {
      word = value2;
    }
    else
    {
      word = 0x80;
    }
    if (state != 0)
    {
      if (value2 < 0)
      {
        word = 0;
      }
      if (value3 < 0)
      {
        word2 = 0;
      }
      entry->f_14 = (s16) (word << 5);
      entry->f_16 = (s16) (word2 << 5);
      gen_callee_002ebd48(entry);
    }
  }
  return;
}

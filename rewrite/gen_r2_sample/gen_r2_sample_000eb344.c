/* GT PSP EBOOT 0x000eb344 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_000eb344(GenObj_r2_sample_GenObjNest_000eb344_1 *value)
{
  GenObj_r2_sample_000eb344_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_r2_sample_000eb344_ptr *entry2;
  u32 *handle;
  gen_callee_003304e0(((void *) value) + 4);
  entry = GT_LOAD_P(void, value->f_38);
  if (entry != 0)
  {
    if (value->f_280 == '\0')
    {
      handle = ((void *) entry) + 0x120;
      entry2 = (void *) (&value->f_40);
      do
      {
        word = entry->f_4;
        word2 = entry->f_8;
        word3 = entry->f_c;
        entry2->f_0 = entry->f_0;
        entry = ((void *) entry) + 0x10;
        entry2->f_4 = word;
        entry2->f_8 = word2;
        entry2->f_c = word3;
        entry2 = ((void *) entry2) + 0x10;
      }
      while (((void *) entry) != handle);
    }
    else
    {
      entry2 = (void *) (&value->f_160);
      do
      {
        word = entry2->f_4;
        word2 = entry2->f_8;
        word3 = entry2->f_c;
        entry->f_0 = entry2->f_0;
        entry2 = ((void *) entry2) + 16;
        entry->f_4 = word;
        entry->f_8 = word2;
        entry->f_c = word3;
        entry = ((void *) entry) + 16;
      }
      while (entry2 != (((void *) value) + 0x280));
      value->f_280 = 0;
    }
  }
  return gen_callee_0033057c(((void *) value) + 4);
}

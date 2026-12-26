/* GT PSP EBOOT 0x001cb7c8 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 gen_c2r3_sample_001cb7c8(u32 value, u32 value2)
{
  GenObj_c2r3_sample_001cb7c8_tmp *entry;
  s32 word;
  entry = gen_callee_001ca03c(gt_ptr_from_u32(value), value2);
  word = 0;
  if (entry != 0)
  {
    entry = gen_callee_001cafe8(value, value2);
    word = (s32) entry->f_20;
  }
  return word;
}

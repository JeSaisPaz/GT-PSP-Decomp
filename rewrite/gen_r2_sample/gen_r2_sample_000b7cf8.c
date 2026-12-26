/* GT PSP EBOOT 0x000b7cf8 - leaf helper */
#include "gen_r2_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r2_sample_000b7cf8(u32 value, GenObj_r2_sample_GenObjNest_000b7cf8_1 *value2, u32 *object3)
{
  GenObj_r2_sample_000b7cf8_tmp *entry;
  u32 word;
  (void) value;
  entry = gen_callee_000b7c40(value2);
  word = 0;
  if (entry != 0)
  {
    if (object3 != 0)
    {
      entry = gen_callee_000b7c70(value2, 1);
      *object3 = entry->f_14;
    }
    word = GT_LOAD_P(GenObj_r2_sample_GenObjNest_000b7cf8_2, value2->f_24)->f_1c;
  }
  return gt_fpu_from_bits(word);
}

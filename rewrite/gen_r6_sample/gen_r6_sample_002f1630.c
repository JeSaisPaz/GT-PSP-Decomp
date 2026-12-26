/* GT PSP EBOOT 0x002f1630 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_002f1630(GenObj_r6_sample_arg0_ecc185 *value, u32 value2)
{
  u32 *handle;
  u32 word;
  handle = gen_callee_0043bd78(value->f_a0, value->f_9a, 4, value2);
  word = 0;
  if (handle != 0)
  {
    word = *handle;
  }
  return word;
}

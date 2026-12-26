/* GT PSP EBOOT 0x001b8c58 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_c2r3_sample_001b8c58(s32 value)
{
  GenObj_c2r3_sample_001b8c58_tmp *entry;
  entry = gen_callee_003fb624();
  if (entry->f_14 == 0)
  {
    return gen_callee_0017966c(value + 0x38);
  }
  return entry;
}

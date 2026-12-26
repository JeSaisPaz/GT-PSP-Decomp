/* GT PSP EBOOT 0x001b4bb4 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001b4bb4(u32 value, s32 value2, void *value3)
{
  gen_callee_00257a28(value3);
  gen_callee_001b4bac(value, value3);
  if (value2 != 0)
  {
    gen_callee_001b64d8(value3, value2);
  }
  gen_callee_00257970(value3);
}

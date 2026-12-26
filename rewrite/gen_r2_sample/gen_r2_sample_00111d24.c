/* GT PSP EBOOT 0x00111d24 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_00111d24(s32 value, s32 value2)
{
  s32 offset;
  s32 offset2;
  offset2 = 0;
  offset = 0;
  do
  {
    offset2 = offset2 + 1;
    gen_callee_00111cb4(value + offset, value2 + offset);
    offset = offset + 0xc;
  }
  while (offset2 != 7);
  return;
}

/* GT PSP EBOOT 0x0033b940 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_0033b940(s32 value, void *value2)
{
  s32 state;
  state = gen_callee_00332170(value + 0x10, value2, 6);
  return (u8) (state == 0);
}

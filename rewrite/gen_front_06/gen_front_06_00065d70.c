/* GT PSP EBOOT 0x00065d70 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00065d70(GenObj_front_06_arg0_9266ff *value)
{
  s32 offset;
  gen_callee_c9ed93_00065ccc(value, 0);
  gen_callee_31352d_00065ce8(value, 0);
  offset = 4;
  gen_callee_423bf5_00067fc0(value->f_4 + 0x4238);
  gen_callee_abee8b_00067f44(value->f_4 + 0x4238, 0);
  do
  {
    offset = offset + (-1);
    gen_callee_4daa64_00067600();
  }
  while (offset != 0);
  return;
}

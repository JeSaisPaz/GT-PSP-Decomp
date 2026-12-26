/* GT PSP EBOOT 0x001ca0f8 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 gen_c2r3_sample_001ca0f8(GenObj_c2r3_sample_arg0_d3a8bc *value)
{
  s32 offset;
  s32 state;
  state = value->f_188;
  offset = gen_callee_001c9fc4(value);
  return ((u32) (state != 0)) + offset;
}

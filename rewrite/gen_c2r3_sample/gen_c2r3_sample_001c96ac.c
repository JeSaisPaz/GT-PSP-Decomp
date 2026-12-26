/* GT PSP EBOOT 0x001c96ac - leaf helper */
#include "gen_c2r3_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_c2r3_sample_001c96ac(GenObj_c2r3_sample_arg0_6f43c9 *value)
{
  GenFrame_001c96ac frame;
  s32 state;
  state = value->f_188;
  if (value->f_120 == 0)
  {
    if (state == 0)
    {
      gen_callee_00257b7c(gen_str_004a2984);
    }
    gen_callee_0016635c(state, 0, 0, 0, frame.f_20);
  }
  else
  {
    if (state == 0)
    {
      gen_callee_00257b7c(gen_str_004a2984);
    }
    gen_callee2_0016635c(state, 0, 0, frame.f_20, 0);
  }
  return gt_fpu_from_bits(frame.f_20[0]);
}

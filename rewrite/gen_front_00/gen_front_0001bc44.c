/* GT PSP EBOOT 0x0001bc44 - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_0001bc44(float value_float)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_0001bc44 frame;
  frame.f_18 = value;
  return gen_callee_0001bb90(frame.f_20, gen_data_004deacc, gen_data_004dead0, 0x10, gen_code_0001bb5c);
}

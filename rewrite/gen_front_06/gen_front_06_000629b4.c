/* GT PSP EBOOT 0x000629b4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000629b4(float value_float, float value2_float, float value3_float, float value4_float, float value5_float)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  gen_data_004dee04 = value5_float;
  gen_data_004dedf4 = value;
  gen_data_004dedf8 = value2;
  gen_data_004dedfc = value3_float;
  gen_data_004dee00 = value4_float;
  return;
}

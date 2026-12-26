/* GT PSP EBOOT 0x00354960 - leaf helper */
#include "gen_bulk2_33_e.h"
#include "../include/gt_fpu.h"

void gen_33_e_00354960(float value_f, float value2_f)
{
  u32 value = gt_fpu_bits(value_f);
  u32 value2 = gt_fpu_bits(value2_f);
  gen_data_00568f38 = value;
  gen_data_00568f3c = gt_fpu_from_bits(value2);
  gen_callee_00354b5c(gen_arru8_00568e00);
  return;
}

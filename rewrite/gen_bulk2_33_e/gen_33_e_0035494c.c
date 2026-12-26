/* GT PSP EBOOT 0x0035494c - leaf helper */
#include "gen_bulk2_33_e.h"
#include "../include/gt_fpu.h"

void gen_33_e_0035494c(float value_f)
{
  u32 value = gt_fpu_bits(value_f);
  gen_data_00568ecc = value;
  gen_callee_00354b5c(gen_arru8_00568e00);
  return;
}

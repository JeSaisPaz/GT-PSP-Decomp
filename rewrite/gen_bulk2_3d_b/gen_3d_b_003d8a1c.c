/* GT PSP EBOOT 0x003d8a1c - leaf helper */
#include "gen_bulk2_3d_b.h"
#include "../include/gt_fpu.h"

void gen_3d_b_003d8a1c(float value_f, float value2_f, GenObj_3d_b_arg2_dda0f1 *value3)
{
  u32 value = gt_fpu_bits(value_f);
  u32 value2 = gt_fpu_bits(value2_f);
  value3->f_88 = value2;
  value3->f_84 = value;
  return;
}

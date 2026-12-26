/* GT PSP EBOOT 0x00402420 - leaf helper */
#include "gen_bulk2_3d_n.h"
#include "../include/gt_fpu.h"

void gen_3d_n_00402420(float value_f, GenObj_3d_n_arg1_564626 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_1b0 = value;
  return;
}

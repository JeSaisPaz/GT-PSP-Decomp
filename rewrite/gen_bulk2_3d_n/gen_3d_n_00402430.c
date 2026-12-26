/* GT PSP EBOOT 0x00402430 - leaf helper */
#include "gen_bulk2_3d_n.h"
#include "../include/gt_fpu.h"

void gen_3d_n_00402430(float value_f, GenObj_3d_n_arg1_3961e4 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_1b4 = value;
  return;
}

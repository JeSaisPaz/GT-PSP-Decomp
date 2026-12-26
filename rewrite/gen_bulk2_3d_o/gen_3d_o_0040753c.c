/* GT PSP EBOOT 0x0040753c - leaf helper */
#include "gen_bulk2_3d_o.h"
#include "../include/gt_fpu.h"

void gen_3d_o_0040753c(float value_f, GenObj_3d_o_arg1_8e1799 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_94 = value;
  return;
}

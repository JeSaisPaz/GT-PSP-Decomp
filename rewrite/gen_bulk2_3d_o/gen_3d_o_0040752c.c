/* GT PSP EBOOT 0x0040752c - leaf helper */
#include "gen_bulk2_3d_o.h"
#include "../include/gt_fpu.h"

void gen_3d_o_0040752c(float value_f, GenObj_3d_o_arg1_d08213 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_90 = value;
  return;
}

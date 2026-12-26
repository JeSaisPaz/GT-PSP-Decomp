/* GT PSP EBOOT 0x0040751c - leaf helper */
#include "gen_bulk2_3d_o.h"
#include "../include/gt_fpu.h"

void gen_3d_o_0040751c(float value_f, GenObj_3d_o_arg1_cb9e5a *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_8c = value;
  return;
}

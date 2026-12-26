/* GT PSP EBOOT 0x00403fd0 - leaf helper */
#include "gen_bulk2_3d_n.h"
#include "../include/gt_fpu.h"

void gen_3d_n_00403fd0(float value_f, GenObj_3d_n_arg1_202f6d *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_1e0 = value;
  return;
}

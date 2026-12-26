/* GT PSP EBOOT 0x00384710 - leaf helper */
#include "gen_bulk2_33_n.h"
#include "../include/gt_fpu.h"

void gen_33_n_00384710(float value_f, GenObj_33_n_arg1_9d0ded *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_110 = 0xffffffff;
  value2->f_10c = value;
  return;
}

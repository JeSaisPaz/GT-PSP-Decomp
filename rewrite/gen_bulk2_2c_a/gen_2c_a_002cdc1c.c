/* GT PSP EBOOT 0x002cdc1c - leaf helper */
#include "gen_bulk2_2c_a.h"
#include "../include/gt_fpu.h"

void gen_2c_a_002cdc1c(float value_f, GenObj_2c_a_arg1_9ca8dc *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_70 = value;
  return;
}

/* GT PSP EBOOT 0x002cde90 - leaf helper */
#include "gen_bulk2_2c_a.h"
#include "../include/gt_fpu.h"

void gen_2c_a_002cde90(float value_f, GenObj_2c_a_arg1_fbf332 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_50 = value;
  return;
}

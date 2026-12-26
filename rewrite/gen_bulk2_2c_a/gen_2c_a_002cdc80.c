/* GT PSP EBOOT 0x002cdc80 - leaf helper */
#include "gen_bulk2_2c_a.h"
#include "../include/gt_fpu.h"

void gen_2c_a_002cdc80(float value_f, GenObj_2c_a_arg1_533db7 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_60 = value;
  return;
}

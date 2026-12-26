/* GT PSP EBOOT 0x002cdccc - leaf helper */
#include "gen_bulk2_2c_a.h"
#include "../include/gt_fpu.h"

void gen_2c_a_002cdccc(float value_f, GenObj_2c_a_arg1_055bcb *value2, s8 value3)
{
  u32 value = gt_fpu_bits(value_f);
  if (value3 == '\0')
  {
    value2->f_54 = value;
  }
  return;
}

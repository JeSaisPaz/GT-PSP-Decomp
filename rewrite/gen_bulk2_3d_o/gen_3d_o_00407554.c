/* GT PSP EBOOT 0x00407554 - leaf helper */
#include "gen_bulk2_3d_o.h"
#include "../include/gt_fpu.h"

void gen_3d_o_00407554(float value_f, GenObj_3d_o_arg1_32a787 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_90 = value;
  value2->f_94 = value;
  return;
}

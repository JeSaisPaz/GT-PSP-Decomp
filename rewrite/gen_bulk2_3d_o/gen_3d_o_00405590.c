/* GT PSP EBOOT 0x00405590 - leaf helper */
#include "gen_bulk2_3d_o.h"
#include "../include/gt_fpu.h"

void gen_3d_o_00405590(float value_f, GenObj_3d_o_arg1_fa688e *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_13c = value;
  return;
}

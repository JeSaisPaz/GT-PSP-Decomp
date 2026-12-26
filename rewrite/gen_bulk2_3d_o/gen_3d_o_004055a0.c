/* GT PSP EBOOT 0x004055a0 - leaf helper */
#include "gen_bulk2_3d_o.h"
#include "../include/gt_fpu.h"

void gen_3d_o_004055a0(float value_f, GenObj_3d_o_arg1_a9c64b *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_140 = value;
  return;
}

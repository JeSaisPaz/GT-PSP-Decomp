/* GT PSP EBOOT 0x0040c228 - leaf helper */
#include "gen_bulk2_3d_p.h"
#include "../include/gt_fpu.h"

void gen_3d_p_0040c228(float value_f, GenObj_3d_p_arg1_61be4b *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_30 = 0xffffffff;
  value2->f_20 = value;
  return;
}

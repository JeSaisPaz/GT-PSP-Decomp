/* GT PSP EBOOT 0x0040c214 - leaf helper */
#include "gen_bulk2_3d_p.h"
#include "../include/gt_fpu.h"

void gen_3d_p_0040c214(float value_f, GenObj_3d_p_arg1_c7f3b2 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_30 = 0xffffffff;
  value2->f_2c = value;
  return;
}

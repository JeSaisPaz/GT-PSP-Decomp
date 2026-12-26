/* GT PSP EBOOT 0x003fbd88 - leaf helper */
#include "gen_bulk2_3d_l.h"
#include "../include/gt_fpu.h"

void gen_3d_l_003fbd88(float value_f, GenObj_3d_l_arg1_ed310c *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_c4 = value;
  return;
}

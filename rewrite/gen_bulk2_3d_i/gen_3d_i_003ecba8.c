/* GT PSP EBOOT 0x003ecba8 - leaf helper */
#include "gen_bulk2_3d_i.h"
#include "../include/gt_fpu.h"

void gen_3d_i_003ecba8(float value_f, GenObj_3d_i_arg1_a9c64b *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_140 = value;
  return;
}

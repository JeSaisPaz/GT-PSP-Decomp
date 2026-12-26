/* GT PSP EBOOT 0x003ecb28 - leaf helper */
#include "gen_bulk2_3d_i.h"
#include "../include/gt_fpu.h"

void gen_3d_i_003ecb28(float value_f, GenObj_3d_i_arg1_622738 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_124 = value;
  return;
}

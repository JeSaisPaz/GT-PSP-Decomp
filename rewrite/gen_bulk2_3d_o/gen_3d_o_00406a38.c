/* GT PSP EBOOT 0x00406a38 - leaf helper */
#include "gen_bulk2_3d_o.h"
#include "../include/gt_fpu.h"

void gen_3d_o_00406a38(float value_f, GenObj_3d_o_arg1_8278d7 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_24c = value;
  return;
}

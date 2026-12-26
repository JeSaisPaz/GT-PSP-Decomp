/* GT PSP EBOOT 0x004055c0 - leaf helper */
#include "gen_bulk2_3d_o.h"
#include "../include/gt_fpu.h"

void gen_3d_o_004055c0(float value_f, GenObj_3d_o_arg1_ca1296 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_148 = value;
  return;
}

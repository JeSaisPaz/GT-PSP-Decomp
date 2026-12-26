/* GT PSP EBOOT 0x00416704 - leaf helper */
#include "gen_bulk2_3d_s.h"
#include "../include/gt_fpu.h"

void gen_3d_s_00416704(float value_f, GenObj_3d_s_arg1_9d3597 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_10 = value;
  return;
}

/* GT PSP EBOOT 0x003fe2c4 - leaf helper */
#include "gen_bulk2_3d_m.h"
#include "../include/gt_fpu.h"

void gen_3d_m_003fe2c4(float value_f, GenObj_3d_m_arg1_fa688e *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_13c = value;
  return;
}

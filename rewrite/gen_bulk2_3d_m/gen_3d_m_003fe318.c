/* GT PSP EBOOT 0x003fe318 - leaf helper */
#include "gen_bulk2_3d_m.h"
#include "../include/gt_fpu.h"

void gen_3d_m_003fe318(float value_f, GenObj_3d_m_arg1_bd2c29 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_144 = value;
  return;
}

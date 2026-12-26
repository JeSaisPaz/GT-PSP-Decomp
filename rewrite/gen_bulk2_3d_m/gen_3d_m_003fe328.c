/* GT PSP EBOOT 0x003fe328 - leaf helper */
#include "gen_bulk2_3d_m.h"
#include "../include/gt_fpu.h"

void gen_3d_m_003fe328(float value_f, GenObj_3d_m_arg1_ca1296 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->f_148 = value;
  return;
}

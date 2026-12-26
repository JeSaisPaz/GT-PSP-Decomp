/* GT PSP EBOOT 0x001645ec - leaf helper */
#include "g2m_b05.h"
#include "../include/gt_fpu.h"
void gen_g2m_b05_001645ec(float value_f, Arg1Object_f42d00 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->u32_c0 = value;
  value2->u32_e0 = value2->u32_e0 | 0x100000;
  return;
}

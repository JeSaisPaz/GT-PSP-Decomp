/* GT PSP EBOOT 0x001645a4 - leaf helper */
#include "g2m_b05.h"
#include "../include/gt_fpu.h"
void gen_g2m_b05_001645a4(float value_f, Arg1Object_1e9a38 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->u32_b4 = value;
  value2->u32_e0 = value2->u32_e0 | 0x100000;
  return;
}

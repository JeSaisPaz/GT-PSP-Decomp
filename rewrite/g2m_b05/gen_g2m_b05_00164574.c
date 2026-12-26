/* GT PSP EBOOT 0x00164574 - leaf helper */
#include "g2m_b05.h"
#include "../include/gt_fpu.h"
void gen_g2m_b05_00164574(float value_f, Arg1Object_462b95 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->u32_ac = value;
  value2->u32_e0 = value2->u32_e0 | 0x100000;
  return;
}

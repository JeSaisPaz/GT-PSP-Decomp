/* GT PSP EBOOT 0x00184f3c - leaf helper */
#include "g2m_b06.h"
#include "../include/gt_fpu.h"
void gen_g2m_b06_00184f3c(float value_f, Arg1Object_6ddb10 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->u32_138 = value;
  return;
}

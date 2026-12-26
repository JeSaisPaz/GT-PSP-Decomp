/* GT PSP EBOOT 0x003e4d18 - leaf helper */
#include "g2m_b15.h"
#include "../include/gt_fpu.h"
void gen_g2m_b15_003e4d18(float value_f, Arg1Object_11f214 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->u32_d4 = value;
  return;
}

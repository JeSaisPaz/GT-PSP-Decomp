/* GT PSP EBOOT 0x0038842c - leaf helper */
#include "g2m_b14.h"
#include "../include/gt_fpu.h"
void gen_g2m_b14_0038842c(float value_f, Arg1Object_8dbdb8 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->u32_84 = value;
  return;
}

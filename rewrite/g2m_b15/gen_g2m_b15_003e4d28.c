/* GT PSP EBOOT 0x003e4d28 - leaf helper */
#include "g2m_b15.h"
#include "../include/gt_fpu.h"
void gen_g2m_b15_003e4d28(float value_f, Arg1Object_dec8df *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->u32_d8 = value;
  return;
}

/* GT PSP EBOOT 0x002bf28c - leaf helper */
#include "g2s_split.h"
#include "../include/gt_fpu.h"
void gen_g2s_split_002bf28c(float value_f, Arg1Object_9d3597 *value2)
{
  u32 value = gt_fpu_bits(value_f);
  value2->u32_10 = value;
  return;
}

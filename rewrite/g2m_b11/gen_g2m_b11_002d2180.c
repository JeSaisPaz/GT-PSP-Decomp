/* GT PSP EBOOT 0x002d2180 - leaf helper */
#include "g2m_b11.h"
#include "../include/gt_fpu.h"
void gen_g2m_b11_002d2180(float value_f, Arg1Object_50524b *value2, s32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  if (value3 == 0)
  {
    value2->u32_30 = value;
  }
  FUN_002b7788(value_f, GT_LOAD_P(void, value2->voidptr_24), value3);
  return;
}

/* GT PSP EBOOT 0x002d1f64 - leaf helper */
#include "g2m_b11.h"
#include "../include/gt_fpu.h"
void gen_g2m_b11_002d1f64(float value_f, Arg1Object_e23c1f *value2, s32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  if (value3 == 0)
  {
    value2->u32_30 = value;
  }
  FUN_002b8034(value_f, GT_LOAD_P(void, value2->voidptr_28), value3);
  return;
}

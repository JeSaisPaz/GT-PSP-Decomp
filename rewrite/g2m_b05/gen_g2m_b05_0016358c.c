/* GT PSP EBOOT 0x0016358c - leaf helper */
#include "g2m_b05.h"
#include "../include/gt_fpu.h"
void gen_g2m_b05_0016358c(float value_f, Arg1Object_3dd1cf *value2)
{
  u32 value = gt_fpu_bits(value_f);
  if (GT_LOAD_P(LocalView_g2m_b05_NestedView_0016358c_1, value2->ptr_d0) != 0)
  {
    GT_LOAD_P(LocalView_g2m_b05_NestedView_0016358c_1, value2->ptr_d0)->u32_20 = value;
  }
  return;
}

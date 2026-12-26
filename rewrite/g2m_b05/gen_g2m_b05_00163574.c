/* GT PSP EBOOT 0x00163574 - leaf helper */
#include "g2m_b05.h"
#include "../include/gt_fpu.h"
float gen_g2m_b05_00163574(Arg0Object_e5c841 *value)
{
  float value_f;
  value_f = GenBitsF32((u32) 0);
  if (GT_LOAD_P(LocalView_g2m_b05_NestedView_00163574_1, value->ptr_d0) != 0)
  {
    value_f = gt_fpu_from_bits(GT_LOAD_P(LocalView_g2m_b05_NestedView_00163574_1, value->ptr_d0)->u32_20);
  }
  return value_f;
}

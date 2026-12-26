/* GT PSP EBOOT 0x002c560c - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002c560c(Arg0Object_e70715 *object, Arg1Object_7be25d *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  if (GT_LOAD_P(LocalView_g2m_b11_NestedView_002c560c_1, value2->ptr_4)->s8_35 == '\0')
  {
    GT_LOAD_FN(Vcall_002c560c_1, GT_LOAD_P(Vtable_002c560c_object, object->ptr_0)->ptr_70)(object, value2, gt_ptr_from_u32(value3), value4, value5, value6, fvalue7);
    return;
  }
  FUN_002d17f8(GT_LOAD_P(LocalView_g2m_b11_NestedView_002c560c_1, value2->ptr_4));
  return;
}

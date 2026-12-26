/* GT PSP EBOOT 0x002b6630 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_002b6630(Arg0Object_786a8f *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  (void) fvalue6;
  return GT_LOAD_FN(Vcall_002b6630_1, GT_LOAD_P(Vtable_002b6630_object, object->ptr_0)->ptr_38)(object, 0.0f, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue7, value8, fvalue9, fvalue10);
}

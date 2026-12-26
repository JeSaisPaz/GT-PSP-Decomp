/* GT PSP EBOOT 0x002bbbe8 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_002bbbe8(Arg0Object_4fc2c9 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002bbbe8_1, GT_LOAD_P(Vtable_002bbbe8_object, object->ptr_0)->ptr_2c)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), value6, fvalue7, fvalue8, fvalue9, fvalue10);
}

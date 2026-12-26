/* GT PSP EBOOT 0x002cc038 - leaf helper */
#include "g2m_b11.h"
void *gen_g2m_b11_002cc038(Arg0Object_85e5c4 *object, Arg1Object_5f5451 *value2, u32 value3, u32 value4, float fvalue5, u32 value6, u32 value7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002cc038_1, GT_LOAD_P(Vtable_002cc038_object, object->ptr_0)->ptr_54)(object, value2->u32_4, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), fvalue5, value6, value7, fvalue8, fvalue9, fvalue10);
}

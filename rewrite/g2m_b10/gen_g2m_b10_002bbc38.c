/* GT PSP EBOOT 0x002bbc38 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_002bbc38(Arg0Object_839c83 *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002bbc38_1, GT_LOAD_P(Vtable_002bbc38_object, object->ptr_0)->ptr_38)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, value8, fvalue9, fvalue10);
}

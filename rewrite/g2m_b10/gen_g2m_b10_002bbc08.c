/* GT PSP EBOOT 0x002bbc08 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_002bbc08(Arg0Object_b115b8 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002bbc08_1, GT_LOAD_P(Vtable_002bbc08_object, object->ptr_0)->ptr_3c)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5, value6, fvalue7, fvalue8, fvalue9, fvalue10);
}

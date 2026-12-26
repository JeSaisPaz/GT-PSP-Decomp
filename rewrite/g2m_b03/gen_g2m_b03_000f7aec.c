/* GT PSP EBOOT 0x000f7aec - leaf helper */
#include "g2m_b03.h"
void *gen_g2m_b03_000f7aec(Arg0Object_c4d9d7 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_000f7aec_1, GT_LOAD_P(Vtable_000f7aec_object, object->ptr_0)->ptr_3c)(gt_u32_from_ptr(object), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5, value6, fvalue7, fvalue8, fvalue9, fvalue10);
}

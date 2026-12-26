/* GT PSP EBOOT 0x002d0388 - leaf helper */
#include "g2m_b11.h"
void *gen_g2m_b11_002d0388(Arg0Object_ceb552 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GT_LOAD_FN(Vcall_002d0388_1, GT_LOAD_P(Vtable_002d0388_object, object->ptr_0)->ptr_24)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), value6, fvalue7, fvalue8, fvalue9, fvalue10);
  return GT_LOAD_FN(Vcall_002d0388_2, GT_LOAD_P(Vtable_002d0388_object, object->ptr_0)->ptr_6c)(object);
}

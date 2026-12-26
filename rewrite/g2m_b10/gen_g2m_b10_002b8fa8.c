/* GT PSP EBOOT 0x002b8fa8 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_002b8fa8(Arg0Object_817ebc *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002b8fa8_1, GT_LOAD_P(Vtable_002b8fa8_object, object->ptr_0)->ptr_28)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}

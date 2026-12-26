/* GT PSP EBOOT 0x001220c8 - leaf helper */
#include "g2m_b04.h"
u32 gen_g2m_b04_001220c8(Arg0Object_3fe71b *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_001220c8_1, GT_LOAD_P(Vtable_001220c8_object, object->ptr_0)->ptr_44)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6, fvalue7, fvalue8, fvalue9, fvalue10);
}

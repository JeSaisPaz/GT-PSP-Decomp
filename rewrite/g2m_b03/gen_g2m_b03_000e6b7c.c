/* GT PSP EBOOT 0x000e6b7c - leaf helper */
#include "g2m_b03.h"
void *gen_g2m_b03_000e6b7c(Arg0Object_c8ff1e *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  value->u32_4e8 = 4;
  return GT_LOAD_FN(Vcall_000e6b7c_1, GT_LOAD_P(Vtable_000e6b7c_obj1, ((LocalView_g2m_b03_000e6b7c_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_40)(((LocalView_g2m_b03_000e6b7c_obj1 *) GT_LOAD_P(void, value->voidptr_538)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), value6, fvalue7, fvalue8, fvalue9, fvalue10);
}

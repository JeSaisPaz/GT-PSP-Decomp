/* GT PSP EBOOT 0x002cffd0 - leaf helper */
#include "g2m_b11.h"
void *gen_g2m_b11_002cffd0(Arg0Object_4d9e03 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002cffd0_1, GT_LOAD_P(Vtable_002cffd0_obj1, ((LocalView_g2m_b11_002cffd0_obj1 *) GT_LOAD_P(void, value->voidptr_14))->ptr_0)->ptr_2c)(((LocalView_g2m_b11_002cffd0_obj1 *) GT_LOAD_P(void, value->voidptr_14)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), value6, fvalue7, fvalue8, fvalue9, fvalue10);
}

/* GT PSP EBOOT 0x002cffe4 - leaf helper */
#include "g2m_b11.h"
void *gen_g2m_b11_002cffe4(Arg0Object_4d9e03 *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002cffe4_1, GT_LOAD_P(Vtable_002cffe4_obj1, ((LocalView_g2m_b11_002cffe4_obj1 *) GT_LOAD_P(void, value->voidptr_14))->ptr_0)->ptr_34)(((LocalView_g2m_b11_002cffe4_obj1 *) GT_LOAD_P(void, value->voidptr_14)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, value8, fvalue9, fvalue10);
}

/* GT PSP EBOOT 0x002cffbc - leaf helper */
#include "g2m_b11.h"
float gen_g2m_b11_002cffbc(Arg0Object_4d9e03 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002cffbc_1, GT_LOAD_P(Vtable_002cffbc_obj1, ((LocalView_g2m_b11_002cffbc_obj1 *) GT_LOAD_P(void, value->voidptr_14))->ptr_0)->ptr_28)(((LocalView_g2m_b11_002cffbc_obj1 *) GT_LOAD_P(void, value->voidptr_14)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}

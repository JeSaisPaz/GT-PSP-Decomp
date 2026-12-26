/* GT PSP EBOOT 0x00095b20 - leaf helper */
#include "g2m_b02.h"
void *gen_g2m_b02_00095b20(Arg0Object_8fb4b7 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_00095b20_1, GT_LOAD_P(Vtable_00095b20_obj1, ((LocalView_g2m_b02_00095b20_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b02_NestedView_00095b20_1, value->ptr_4)->voidptr_b04))->ptr_0)->ptr_10)(((LocalView_g2m_b02_00095b20_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b02_NestedView_00095b20_1, value->ptr_4)->voidptr_b04)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}

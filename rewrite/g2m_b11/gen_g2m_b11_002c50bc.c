/* GT PSP EBOOT 0x002c50bc - leaf helper */
#include "g2m_b11.h"
void *gen_g2m_b11_002c50bc(u32 value, Arg1Object_8bd0b0 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value;
  return GT_LOAD_FN(Vcall_002c50bc_1, GT_LOAD_P(Vtable_002c50bc_obj1, ((LocalView_g2m_b11_002c50bc_obj1 *) (((u8 *) GT_LOAD_P(void, value2->voidptr_4)) + 8))->ptr_0)->ptr_10)(value2->s32_4 + 8, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}

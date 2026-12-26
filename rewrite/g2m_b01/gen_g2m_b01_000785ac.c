/* GT PSP EBOOT 0x000785ac - leaf helper */
#include "g2m_b01.h"
void *gen_g2m_b01_000785ac(Arg0Object_fa091b *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_000785ac_1, GT_LOAD_P(Vtable_000785ac_obj1, ((LocalView_g2m_b01_000785ac_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b01_NestedView_000785ac_1, value->ptr_4)->voidptr_0))->ptr_0)->ptr_c)(gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4)))) + 0x0))), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}

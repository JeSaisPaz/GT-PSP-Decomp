/* GT PSP EBOOT 0x000ad9bc - leaf helper */
#include "g2m_b02.h"
void *gen_g2m_b02_000ad9bc(u32 value, Arg1Object_f8acf9 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_000ad9bc_1, GT_LOAD_P(Vtable_000ad9bc_object2, object2->ptr_0)->ptr_34)(object2, value, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, value8, fvalue9, fvalue10);
}

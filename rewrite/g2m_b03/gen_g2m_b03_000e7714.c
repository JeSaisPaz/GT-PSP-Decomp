/* GT PSP EBOOT 0x000e7714 - leaf helper */
#include "g2m_b03.h"
u32 gen_g2m_b03_000e7714(Arg0Object_be0548 *value, u32 value2)
{
  return GT_LOAD_FN(Vcall_000e7714_1, GT_LOAD_P(Vtable_000e7714_obj1, ((LocalView_g2m_b03_000e7714_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_e8)(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x538))), gt_ptr_from_u32(value2));
}

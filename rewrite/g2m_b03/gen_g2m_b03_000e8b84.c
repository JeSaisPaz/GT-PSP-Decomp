/* GT PSP EBOOT 0x000e8b84 - leaf helper */
#include "g2m_b03.h"
void *gen_g2m_b03_000e8b84(Arg0Object_be0548 *value, u32 value2, s32 value3)
{
  return GT_LOAD_FN(Vcall_000e8b84_1, GT_LOAD_P(Vtable_000e8b84_obj1, ((LocalView_g2m_b03_000e8b84_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_f4)(GT_LOAD_P(void, value->voidptr_538), 0, 0xffffffff, 0, value2, value3 << 1);
}

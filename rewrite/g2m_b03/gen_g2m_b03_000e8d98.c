/* GT PSP EBOOT 0x000e8d98 - leaf helper */
#include "g2m_b03.h"
void *gen_g2m_b03_000e8d98(Arg0Object_be0548 *value, s32 value2)
{
  u32 result;
  result = 2;
  if (value2 == (-1))
  {
    result = 0;
  }
  return GT_LOAD_FN(Vcall_000e8d98_1, GT_LOAD_P(Vtable_000e8d98_obj1, ((LocalView_g2m_b03_000e8d98_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_f4)(GT_LOAD_P(void, value->voidptr_538), result, value2, 1, ((void *) value) + 0x128, 0x50);
}

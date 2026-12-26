/* GT PSP EBOOT 0x000e71bc - leaf helper */
#include "g2m_b03.h"
void *gen_g2m_b03_000e71bc(Arg0Object_be0548 *value, u32 value2_word, u32 value3, float fvalue4)
{
  u8 value2 = (u8) value2_word;
  return GT_LOAD_FN(Vcall_000e71bc_1, GT_LOAD_P(Vtable_000e71bc_obj1, ((LocalView_g2m_b03_000e71bc_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_8c)(GT_LOAD_P(void, value->voidptr_538), value2, value3, fvalue4);
}

/* GT PSP EBOOT 0x0030c4c4 - leaf helper */
#include "g2m_b12.h"
void *gen_g2m_b12_0030c4c4(Arg0Object_65c52a *object, u32 value2, u32 value3, u32 value4, float fvalue5)
{
  (void) value3;
  return GT_LOAD_FN(Vcall_0030c4c4_1, GT_LOAD_P(Vtable_0030c4c4_object, object->ptr_0)->ptr_88)(object, value2, 1, value4, 0, 0, fvalue5);
}

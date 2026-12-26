/* GT PSP EBOOT 0x001ed77c - leaf helper */
#include "g2m_b07.h"
u32 gen_g2m_b07_001ed77c(Arg0Object_66932a *object, u32 value2)
{
  FUN_001dc288(object, value2);
  return GT_LOAD_FN(Vcall_001ed77c_1, GT_LOAD_P(Vtable_001ed77c_object, object->ptr_0)->ptr_230)(object, 1);
}

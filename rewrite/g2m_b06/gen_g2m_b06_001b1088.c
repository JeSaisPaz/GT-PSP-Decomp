/* GT PSP EBOOT 0x001b1088 - leaf helper */
#include "g2m_b06.h"
u32 gen_g2m_b06_001b1088(Arg0Object_ae8c45 *object, u32 value2, u32 value3)
{
  return GT_LOAD_FN(Vcall_001b1088_1, GT_LOAD_P(Vtable_001b1088_object, object->ptr_0)->ptr_19c)(object, value2, value3);
}

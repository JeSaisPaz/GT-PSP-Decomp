/* GT PSP EBOOT 0x002d0344 - leaf helper */
#include "g2m_b11.h"
u32 gen_g2m_b11_002d0344(Arg0Object_15486c *object, Arg1Object_cd63f9 *object2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  (void) value3;
  object->s32_64 = object2->u32_4;
  GT_LOAD_FN(Vcall_002d0344_1, GT_LOAD_P(Vtable_002d0344_object, object->ptr_0)->ptr_68)(object, object2->u32_0, 0, value4, value5, value6);
  return GT_LOAD_FN(Vcall_002d0344_2, GT_LOAD_P(Vtable_002d0344_object, object->ptr_0)->ptr_58)(object);
}

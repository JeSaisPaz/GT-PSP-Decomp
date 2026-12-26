/* GT PSP EBOOT 0x003e4c18 - leaf helper */
#include "g2m_b15.h"
void *gen_g2m_b15_003e4c18(Arg0Object_31edd6 *object, u32 value2, u32 value3, u32 value4, float fvalue5, float fvalue6, u32 value7, u32 value8, float fvalue9, float fvalue10)
{
  (void) value7;
  return GT_LOAD_FN(Vcall_003e4c18_1, GT_LOAD_P(Vtable_003e4c18_object, object->ptr_0)->ptr_38)(object, value2, value4, value3 - 1, value4 + 4, fvalue5, fvalue6, value8, fvalue9, fvalue10);
}

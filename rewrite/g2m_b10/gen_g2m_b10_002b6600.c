/* GT PSP EBOOT 0x002b6600 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_002b6600(float value, Arg1Object_80c894 *object, u32 value2, u32 value3, u32 value4, u32 value6, u32 value7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) fvalue8;
  return GT_LOAD_FN(Vcall_002b6600_1, GT_LOAD_P(Vtable_002b6600_object2, object->ptr_0)->ptr_34)(object, value2, value3, value4 & 0xff, 0.0f, value, gt_ptr_from_u32(value6), value7, fvalue9, fvalue10);
}

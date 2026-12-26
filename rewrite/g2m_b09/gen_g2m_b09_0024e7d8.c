/* GT PSP EBOOT 0x0024e7d8 - leaf helper */
#include "g2m_b09.h"
void gen_g2m_b09_0024e7d8(Arg0Object_73a28e *object, u32 value2, u32 value3)
{
  GT_LOAD_FN(Vcall_0024e7d8_1, GT_LOAD_P(Vtable_0024e7d8_object, object->ptr_0)->ptr_12c)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  return;
}

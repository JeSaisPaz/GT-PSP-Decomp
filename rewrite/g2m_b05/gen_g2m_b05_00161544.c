/* GT PSP EBOOT 0x00161544 - leaf helper */
#include "g2m_b05.h"
void *gen_g2m_b05_00161544(Arg0Object_96ee61 *object, u32 value2, u32 value3, float fvalue4)
{
  return GT_LOAD_FN(Vcall_00161544_1, GT_LOAD_P(Vtable_00161544_object, object->ptr_0)->ptr_118)(gt_u32_from_ptr(object), gt_ptr_from_u32(value2), value3, fvalue4);
}

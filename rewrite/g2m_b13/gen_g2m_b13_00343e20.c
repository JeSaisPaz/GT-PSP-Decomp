/* GT PSP EBOOT 0x00343e20 - leaf helper */
#include "g2m_b13.h"
void *gen_g2m_b13_00343e20(Arg0Object_f04568 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  return GT_LOAD_FN(Vcall_00343e20_1, GT_LOAD_P(Vtable_00343e20_object, object->ptr_0)->ptr_7c)(gt_u32_from_ptr(object), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6);
}

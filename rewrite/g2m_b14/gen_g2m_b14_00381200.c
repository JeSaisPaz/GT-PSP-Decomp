/* GT PSP EBOOT 0x00381200 - leaf helper */
#include "g2m_b14.h"
void *gen_g2m_b14_00381200(Arg0Object_dc68a8 *object, u32 value2, u32 value3)
{
  return GT_LOAD_FN(Vcall_00381200_1, GT_LOAD_P(Vtable_00381200_object, object->ptr_0)->ptr_a0)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
}

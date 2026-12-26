/* GT PSP EBOOT 0x00383544 - leaf helper */
#include "g2m_b14.h"
void *gen_g2m_b14_00383544(Arg0Object_8b4824 *object, u32 value2, u32 value3)
{
  return GT_LOAD_FN(Vcall_00383544_1, GT_LOAD_P(Vtable_00383544_object, object->ptr_0)->ptr_a0)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
}

/* GT PSP EBOOT 0x003a9f04 - leaf helper */
#include "g2m_b14.h"
u32 gen_g2m_b14_003a9f04(Arg0Object_675590 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  (void) value2;
  return GT_LOAD_FN(Vcall_003a9f04_1, GT_LOAD_P(Vtable_003a9f04_object, object->ptr_0)->ptr_80)(object, 1, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6);
}

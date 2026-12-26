/* GT PSP EBOOT 0x001620c0 - leaf helper */
#include "g2m_b05.h"
u32 gen_g2m_b05_001620c0(Arg0Object_55f5e1 *object, u32 value2, u32 value3)
{
  return GT_LOAD_FN(Vcall_001620c0_1, GT_LOAD_P(Vtable_001620c0_object, object->ptr_0)->ptr_214)(object, gt_ptr_from_u32(value2), value3);
}

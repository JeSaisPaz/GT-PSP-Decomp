/* GT PSP EBOOT 0x00272ef0 - leaf helper */
#include "g2m_b09.h"
u32 gen_g2m_b09_00272ef0(u32 value, Arg1Object_13c4fd *object2)
{
  GT_LOAD_FN(Vcall_00272ef0_1, GT_LOAD_P(Vtable_00272ef0_object2, object2->ptr_0)->ptr_c)(gt_ptr_from_u32(value), object2);
  return value;
}

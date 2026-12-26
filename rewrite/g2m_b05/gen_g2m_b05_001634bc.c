/* GT PSP EBOOT 0x001634bc - leaf helper */
#include "g2m_b05.h"
void *gen_g2m_b05_001634bc(Arg0Object_7a2203 *object, u32 value2)
{
  return GT_LOAD_FN(Vcall_001634bc_1, GT_LOAD_P(Vtable_001634bc_object, object->ptr_0)->ptr_1ac)(gt_u32_from_ptr(object), value2);
}

/* GT PSP EBOOT 0x003827c8 - leaf helper */
#include "g2m_b14.h"
void *gen_g2m_b14_003827c8(Arg0Object_55effa *object, float fvalue2)
{
  return GT_LOAD_FN(Vcall_003827c8_1, GT_LOAD_P(Vtable_003827c8_object, object->ptr_0)->ptr_120)(gt_u32_from_ptr(object), fvalue2);
}

/* GT PSP EBOOT 0x00455514 - leaf helper */
#include "g2x_extra.h"
u32 gen_g2x_extra_00455514(u32 value, Arg1Object_98b11e *object2)
{
  GT_LOAD_FN(Vcall_00455514_1, GT_LOAD_P(Vtable_00455514_object2, object2->ptr_0)->ptr_10)(gt_ptr_from_u32(value), object2);
  return value;
}

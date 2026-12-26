/* GT PSP EBOOT 0x0045494c - leaf helper */
#include "g2x_extra.h"
u32 gen_g2x_extra_0045494c(u32 value, Arg1Object_52c4a7 *object2)
{
  GT_LOAD_FN(Vcall_0045494c_1, GT_LOAD_P(Vtable_0045494c_object2, object2->ptr_0)->ptr_10)(gt_ptr_from_u32(value), object2);
  return value;
}

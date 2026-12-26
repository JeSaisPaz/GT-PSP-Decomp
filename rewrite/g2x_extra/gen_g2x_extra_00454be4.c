/* GT PSP EBOOT 0x00454be4 - leaf helper */
#include "g2x_extra.h"
u32 gen_g2x_extra_00454be4(u32 value, Arg1Object_8596fb *object2)
{
  GT_LOAD_FN(Vcall_00454be4_1, GT_LOAD_P(Vtable_00454be4_object2, object2->ptr_0)->ptr_10)(gt_ptr_from_u32(value), object2);
  return value;
}

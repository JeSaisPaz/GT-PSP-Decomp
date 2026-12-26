/* GT PSP EBOOT 0x00454c14 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_00454c14(u32 value, Arg1Object_32d585 *object2)
{
  GT_LOAD_FN(Vcall_00454c14_1, GT_LOAD_P(Vtable_00454c14_object2, object2->ptr_0)->ptr_14)(gt_ptr_from_u32(value), object2);
  return value;
}

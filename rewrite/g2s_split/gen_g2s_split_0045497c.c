/* GT PSP EBOOT 0x0045497c - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_0045497c(u32 value, Arg1Object_024fda *object2)
{
  GT_LOAD_FN(Vcall_0045497c_1, GT_LOAD_P(Vtable_0045497c_object2, object2->ptr_0)->ptr_14)(gt_ptr_from_u32(value), object2);
  return value;
}

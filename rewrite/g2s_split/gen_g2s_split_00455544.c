/* GT PSP EBOOT 0x00455544 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_00455544(u32 value, Arg1Object_c9cd5c *object2)
{
  GT_LOAD_FN(Vcall_00455544_1, GT_LOAD_P(Vtable_00455544_object2, object2->ptr_0)->ptr_14)(gt_ptr_from_u32(value), object2);
  return value;
}

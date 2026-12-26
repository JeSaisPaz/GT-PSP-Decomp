/* GT PSP EBOOT 0x0020b15c - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020b15c(Arg0Object_122aea *object, u32 value2, u32 value3)
{
  (void) value2;
  return GT_LOAD_FN(Vcall_0020b15c_1, GT_LOAD_P(Vtable_0020b15c_object, object->ptr_0)->ptr_1a8)(object, 1, gt_ptr_from_u32(value3));
}

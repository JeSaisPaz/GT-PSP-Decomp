/* GT PSP EBOOT 0x00455574 - leaf helper */
#include "g3_missing.h"
u32 gen_g3_missing_00455574(u32 value, Arg1Object_c0245a *object2)
{
  GT_LOAD_FN(Vcall_00455574_1, GT_LOAD_P(Vtable_00455574_object2, object2->ptr_0)->ptr_18)(gt_ptr_from_u32(value), object2);
  return value;
}

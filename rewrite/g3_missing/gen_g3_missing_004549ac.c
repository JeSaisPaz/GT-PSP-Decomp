/* GT PSP EBOOT 0x004549ac - leaf helper */
#include "g3_missing.h"
u32 gen_g3_missing_004549ac(u32 value, Arg1Object_f7664f *object2)
{
  GT_LOAD_FN(Vcall_004549ac_1, GT_LOAD_P(Vtable_004549ac_object2, object2->ptr_0)->ptr_18)(gt_ptr_from_u32(value), object2);
  return value;
}

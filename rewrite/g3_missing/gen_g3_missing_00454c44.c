/* GT PSP EBOOT 0x00454c44 - leaf helper */
#include "g3_missing.h"
u32 gen_g3_missing_00454c44(u32 value, Arg1Object_0fd07f *object2)
{
  GT_LOAD_FN(Vcall_00454c44_1, GT_LOAD_P(Vtable_00454c44_object2, object2->ptr_0)->ptr_18)(gt_ptr_from_u32(value), object2);
  return value;
}

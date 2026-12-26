/* GT PSP EBOOT 0x001f128c - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f128c(Arg0Object_dcd9be *value)
{
  return GT_LOAD_FN(Vcall_001f128c_1, GT_LOAD_P(Vtable_001f128c_obj1, ((LocalView_b07_proj_03_001f128c_obj1 *) GT_LOAD_P(void, value->voidptr_20))->ptr_0)->ptr_178)(((LocalView_b07_proj_03_001f128c_obj1 *) GT_LOAD_P(void, value->voidptr_20)));
}

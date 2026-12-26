/* GT PSP EBOOT 0x001dc288 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dc288(Arg0Object_7d33fa *object, u32 value2)
{
  FUN_af41_001670e4(object, value2);
  GT_LOAD_FN(Vcall_001dc288_1, GT_LOAD_P(Vtable_001dc288_object, object->ptr_0)->ptr_230)(object, 1);
  FUN_1eba_001dc0e4(object);
  return;
}

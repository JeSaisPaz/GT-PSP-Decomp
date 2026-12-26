/* GT PSP EBOOT 0x001dcde4 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dcde4(s32 value, Arg1Object_199523 *object2, s32 value3)
{
  if (value3 == 0)
  {
    FUN_00203ce0(gt_ptr_from_u32(value), object2);
    return;
  }
  GT_LOAD_FN(Vcall_001dcde4_1, GT_LOAD_P(Vtable_001dcde4_object2, object2->ptr_0)->ptr_108)(object2, value + 0x130, gt_ptr_from_u32(value3));
  FUN_8803_001dc768(0, 0, value, object2, value3, 0, 1);
  return;
}

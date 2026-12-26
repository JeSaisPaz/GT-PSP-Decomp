/* GT PSP EBOOT 0x001dcd60 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dcd60(Arg0Object_ac2d08 *value, Arg1Object_d92920 *object2, s32 value3)
{
  if (value3 == 0)
  {
    FUN_00203b70(value, object2);
    return;
  }
  GT_LOAD_FN(Vcall_001dcd60_1, GT_LOAD_P(Vtable_001dcd60_object2, object2->ptr_0)->ptr_108)(object2, ((void *) value) + 0x160, gt_ptr_from_u32(value3));
  FUN_001dc768(value->f32_150, value->f32_154, value, object2, value3, 0, 0);
  return;
}

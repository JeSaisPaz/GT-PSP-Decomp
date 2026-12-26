/* GT PSP EBOOT 0x001fc5c0 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fc5c0(void *value, Arg1Object_a600aa *object2)
{
  LocalView_b07_proj_04_001fc5c0_tmp *object_ptr;
  s32 state;
  object_ptr = (void *) GT_LOAD_FN(Vcall_001fc5c0_1, GT_LOAD_P(Vtable_001fc5c0_object2, object2->ptr_0)->ptr_16c)(object2, gt_u32_from_ptr(object2));
  if (((object_ptr == 0) || ((state = FUN_00161ce8(value, 0, 0), state == 0))) || ((object_ptr->u32_e0 & 0x1000) != 0))
  {
    return;
  }
  FUN_e98c_00166824(object_ptr, 1);
  return;
}

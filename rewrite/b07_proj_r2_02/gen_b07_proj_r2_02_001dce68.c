/* GT PSP EBOOT 0x001dce68 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dce68(Arg0Object_d2b6bd *value, void *value2)
{
  s32 state;
  LocalView_b07_proj_r2_02_001dce68_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, value->voidptr_210);
  if ((object_ptr != 0) && ((state = GT_LOAD_FN(Vcall_001dce68_1, GT_LOAD_P(Vtable_001dce68_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, value2), state != 0)))
  {
    object_ptr = GT_LOAD_P(void, value->voidptr_220);
    if ((object_ptr != 0) && ((state = GT_LOAD_FN(Vcall_001dce68_1, GT_LOAD_P(Vtable_001dce68_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0), state != 0)))
    {
      FUN_001dcd60(value, value2, value->u32_220);
    }
    FUN_001dcb3c(value, value2, value->u32_210);
    object_ptr = GT_LOAD_P(void, value->voidptr_218);
    if ((object_ptr != 0) && ((state = GT_LOAD_FN(Vcall_001dce68_1, GT_LOAD_P(Vtable_001dce68_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0), state != 0)))
    {
      FUN_001dcde4(value, value2, value->u32_218);
      return;
    }
  }
  return;
}

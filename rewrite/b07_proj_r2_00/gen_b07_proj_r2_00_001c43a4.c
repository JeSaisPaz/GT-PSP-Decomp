/* GT PSP EBOOT 0x001c43a4 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c43a4(Arg0Object_14b2fb *value)
{
  LocalView_b07_proj_r2_00_001c43a4_tmp *object_ptr;
  object_ptr = GT_LOAD_P(void, value->voidptr_2c);
  if (object_ptr != 0)
  {
    FUN_003fcfec(((void *) object_ptr) + 0x18, object_ptr->u32_20);
    FUN_003fd2fc(object_ptr, object_ptr->u32_8);
    FUN_00360654(object_ptr);
  }
  if (GT_LOAD_P(void, value->voidptr_30) == (&value->s32_30))
  {
    value->u32_2c = 0;
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c43a4_tmp, value->ptr_34);
  value->u32_2c = object_ptr->u32_8;
  FUN_00358094(object_ptr);
  thunk_FUN_00331254(object_ptr, 0xc, 4);
  return;
}

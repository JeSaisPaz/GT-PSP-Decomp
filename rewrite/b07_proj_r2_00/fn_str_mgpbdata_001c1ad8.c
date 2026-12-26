/* GT PSP EBOOT 0x001c1ad8 - leaf helper */
#include "b07_proj_r2_00.h"
u32 fn_str_mgpbdata_001c1ad8(Arg0Object_095574 *value, u32 *object2)
{
  LocalView_b07_proj_r2_00_001c1ad8_tmp *object_ptr;
  u32 result;
  s32 state;
  FUN_003304e0(gen_arru8_004f0e98);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c1ad8_tmp, value->ptr_54);
  do
  {
    if (((void *) object_ptr) == (((void *) value) + 0x4c))
    {
      result = 0;
      label_1:
      FUN_73c9_0033057c(gen_arru8_004f0e98);

      return result;
    }
    state = object_ptr->s32_14;
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a238c);
    }
    state = FUN_001ecb0c(state, *object2);
    if (state != 0)
    {
      object_ptr = GT_LOAD_P(void, object_ptr->voidptr_14);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a238c);
        result = *object2;
      }
      else
      {
        result = *object2;
      }
      result = FUN_001ecb28(object_ptr, result);
      goto label_1;
    }
    object_ptr = gt_ptr_from_u32((u32) FUN_0035b100(object_ptr));
  }
  while (1);
}

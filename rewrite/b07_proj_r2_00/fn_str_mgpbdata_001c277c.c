/* GT PSP EBOOT 0x001c277c - leaf helper */
#include "b07_proj_r2_00.h"
u32 fn_str_mgpbdata_001c277c(Arg0Object_1aa010 *value, u32 *object2)
{
  LocalView_b07_proj_r2_00_001c277c_tmp *object_ptr;
  u32 word;
  s32 state;
  FUN_003304e0(gen_arru8_004f0e98);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c277c_tmp, value->ptr_54);
  if (((void *) object_ptr) == (((void *) value) + 0x4c))
  {
    word = 0;
  }
  else
  {
    do
    {
      state = object_ptr->s32_14;
      if (state == 0)
      {
        FUN_00257b7c(gen_str_004a238c);
      }
      state = FUN_001ecb0c(state, *object2);
      if (state != 0)
      {
        word = 1;
        goto label_1;
      }
      object_ptr = FUN_91c7_0035b100(object_ptr);
    }
    while ((((void *) value) + 0x4c) != object_ptr);
    word = 0;
  }
  label_1:
  FUN_73c9_0033057c(gen_arru8_004f0e98);

  return word;
}

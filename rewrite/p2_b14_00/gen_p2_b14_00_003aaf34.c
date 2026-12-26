/* GT PSP EBOOT 0x003aaf34 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_003aaf34(Arg0Object_5e2ddf *value, s32 value2_word)
{
  s8 value2 = (s8) value2_word;
  LocalView_p2_b14_00_003aaf34_tmp *object_ptr;
  if (value2 == '\0')
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003aaf34_tmp, value->ptr_8);
    GT_STORE_P(object_ptr->ptr_78 , value);
    GT_STORE_P(object_ptr->voidptr_74 , (void *) gen_func_003ab064);
    object_ptr->u32_6c = 0;
    object_ptr->u32_70 = 0;
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003aaf34_tmp, value->ptr_8);
  GT_STORE_P(object_ptr->voidptr_6c , (void *) gen_func_003ab270);
  GT_STORE_P(object_ptr->voidptr_74 , (void *) gen_func_003ab064);
  GT_STORE_P(object_ptr->ptr_70 , (void *) value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  return;
}

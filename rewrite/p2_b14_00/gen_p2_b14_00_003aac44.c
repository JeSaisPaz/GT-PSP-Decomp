/* GT PSP EBOOT 0x003aac44 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_003aac44(Arg0Object_1b5eb8 *value)
{
  LocalView_p2_b14_00_003aac44_tmp *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003aac44_tmp, value->ptr_8);
  GT_STORE_P(value->voidptr_10 , (void *) gen_func_003ab170);
  GT_STORE_P(value->ptr_14 , value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  GT_STORE_P(object_ptr->voidptr_74 , (void *) gen_func_003ab064);
  object_ptr->u32_6c = 0;
  object_ptr->u32_70 = 0;
  return;
}

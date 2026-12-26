/* GT PSP EBOOT 0x003b8758 - leaf helper */
#include "p2_b14_01.h"
void gen_p2_b14_01_003b8758(Arg0Object_5e5061 *value)
{
  LocalView_p2_b14_01_003b8758_tmp *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b14_01_003b8758_tmp, value->ptr_8);
  GT_STORE_P(value->voidptr_10 , (void *) gen_func_003bc090);
  GT_STORE_P(value->ptr_14 , value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  GT_STORE_P(object_ptr->ptr_74 , gen_code_003bbf84);
  object_ptr->u32_6c = 0;
  object_ptr->u32_70 = 0;
  return;
}

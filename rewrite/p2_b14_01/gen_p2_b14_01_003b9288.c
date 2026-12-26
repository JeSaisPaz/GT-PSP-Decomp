/* GT PSP EBOOT 0x003b9288 - leaf helper */
#include "p2_b14_01.h"
void gen_p2_b14_01_003b9288(Arg0Object_104f05 *value, s8 value2)
{
  LocalView_p2_b14_01_003b9288_tmp *object_ptr;
  if (value2 == '\0')
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b14_01_003b9288_tmp, value->ptr_8);
    GT_STORE_P(object_ptr->ptr_78 , value);
    GT_STORE_P(object_ptr->ptr_74 , gen_code_003bbf84);
    object_ptr->u32_6c = 0;
    object_ptr->u32_70 = 0;
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b14_01_003b9288_tmp, value->ptr_8);
  GT_STORE_P(object_ptr->voidptr_6c , (void *) gen_func_003bc190);
  GT_STORE_P(object_ptr->ptr_74 , gen_code_003bbf84);
  GT_STORE_P(object_ptr->ptr_70 , (void *) value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  return;
}

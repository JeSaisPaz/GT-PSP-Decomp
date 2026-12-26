/* GT PSP EBOOT 0x003dc590 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003dc590(Arg0Object_02d085 *value, s8 value2)
{
  LocalView_p2_b15_00_003dc590_tmp *object_ptr;
  if (value2 == '\0')
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003dc590_tmp, value->ptr_8);
    GT_STORE_P(object_ptr->ptr_78 , value);
    GT_STORE_P(object_ptr->voidptr_74 , (void *) (gen_func_003dceb8));
    object_ptr->u32_6c = 0;
    object_ptr->u32_70 = 0;
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003dc590_tmp, value->ptr_8);
  GT_STORE_P(object_ptr->voidptr_6c , (void *) gen_func_003dd0c4);
  GT_STORE_P(object_ptr->voidptr_74 , (void *) (gen_func_003dceb8));
  GT_STORE_P(object_ptr->ptr_70 , (void *) value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  return;
}

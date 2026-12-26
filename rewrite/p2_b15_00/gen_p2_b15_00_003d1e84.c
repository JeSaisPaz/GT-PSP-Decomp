/* GT PSP EBOOT 0x003d1e84 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003d1e84(Arg0Object_4f8e12 *value, u32 value2)
{
  LocalView_p2_b15_00_003d1e84_tmp *object_ptr;
  if ((s8) value2 == '\0')
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d1e84_tmp, value->ptr_8);
    GT_STORE_P(object_ptr->ptr_78 , value);
    GT_STORE_P(object_ptr->voidptr_74 , (void *) gen_func_003d2860);
    object_ptr->u32_6c = 0;
    object_ptr->u32_70 = 0;
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d1e84_tmp, value->ptr_8);
  GT_STORE_P(object_ptr->voidptr_6c , (void *) gen_func_003d2a6c);
  GT_STORE_P(object_ptr->voidptr_74 , (void *) gen_func_003d2860);
  GT_STORE_P(object_ptr->ptr_70 , (void *) value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  return;
}

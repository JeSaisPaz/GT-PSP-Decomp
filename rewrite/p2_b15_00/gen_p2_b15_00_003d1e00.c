/* GT PSP EBOOT 0x003d1e00 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003d1e00(Arg0Object_959eed *value, s8 value2)
{
  LocalView_p2_b15_00_003d1e00_tmp *object_ptr;
  if (value2 == '\0')
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d1e00_tmp, value->ptr_8);
    GT_STORE_P(object_ptr->ptr_78 , value);
    GT_STORE_P(object_ptr->voidptr_74 , (void *) (gen_func_003d2e64));
    object_ptr->u32_6c = 0;
    object_ptr->u32_70 = 0;
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d1e00_tmp, value->ptr_8);
  GT_STORE_P(object_ptr->voidptr_6c , (void *) gen_func_003d3070);
  GT_STORE_P(object_ptr->voidptr_74 , (void *) (gen_func_003d2e64));
  GT_STORE_P(object_ptr->ptr_70 , (void *) value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  return;
}

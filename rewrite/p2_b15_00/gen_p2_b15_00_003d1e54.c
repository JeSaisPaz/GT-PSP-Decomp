/* GT PSP EBOOT 0x003d1e54 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003d1e54(Arg0Object_62f03a *value)
{
  LocalView_p2_b15_00_003d1e54_tmp *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003d1e54_tmp, value->ptr_8);
  GT_STORE_P(value->voidptr_10 , (void *) gen_func_003d2f70);
  GT_STORE_P(value->ptr_14 , value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  GT_STORE_P(object_ptr->voidptr_74 , (void *) (gen_func_003d2e64));
  object_ptr->u32_6c = 0;
  object_ptr->u32_70 = 0;
  return;
}

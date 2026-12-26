/* GT PSP EBOOT 0x00180314 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_00180314(void)
{
  LocalView_p2_b06_00_00180314_tmp *object_ptr;
  object_ptr = FUN_003eb7e8();
  FUN_003e5b60(object_ptr, object_ptr->u32_8);
  GT_STORE_P(object_ptr->ptr_10 , ((void *) object_ptr) + 4);
  object_ptr->u32_14 = 0;
  GT_STORE_P(object_ptr->ptr_c , ((void *) object_ptr) + 4);
  object_ptr->u32_8 = 0;
  return;
}

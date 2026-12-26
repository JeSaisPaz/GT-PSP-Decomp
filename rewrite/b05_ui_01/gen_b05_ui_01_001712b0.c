/* GT PSP EBOOT 0x001712b0 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_001712b0(void)
{
  LocalView_b05_ui_01_001712b0_tmp *object_ptr;
  object_ptr = FUN_003e8e24();
  FUN_003e5b60(object_ptr, object_ptr->u32_8);
  GT_STORE_P(object_ptr->ptr_10 , ((void *) object_ptr) + 4);
  object_ptr->u32_14 = 0;
  GT_STORE_P(object_ptr->ptr_c , ((void *) object_ptr) + 4);
  object_ptr->u32_8 = 0;
  return;
}

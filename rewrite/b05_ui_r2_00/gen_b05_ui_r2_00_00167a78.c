/* GT PSP EBOOT 0x00167a78 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00167a78(void)
{
  LocalView_b05_ui_r2_00_00167a78_tmp *object_ptr;
  object_ptr = FUN_003e5c08();
  FUN_003e5b60(object_ptr, object_ptr->u32_8);
  GT_STORE_P(object_ptr->ptr_10 , ((void *) object_ptr) + 4);
  object_ptr->u32_14 = 0;
  GT_STORE_P(object_ptr->ptr_c , ((void *) object_ptr) + 4);
  object_ptr->u32_8 = 0;
  return;
}

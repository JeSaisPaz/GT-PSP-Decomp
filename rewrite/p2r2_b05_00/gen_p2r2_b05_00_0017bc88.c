/* GT PSP EBOOT 0x0017bc88 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017bc88(void)
{
  LocalView_p2r2_b05_00_0017bc88_tmp *object_ptr;
  object_ptr = FUN_003eafa0();
  FUN_003e5b60(object_ptr, object_ptr->u32_8);
  GT_STORE_P(object_ptr->ptr_10 , ((void *) object_ptr) + 4);
  object_ptr->u32_14 = 0;
  GT_STORE_P(object_ptr->ptr_c , ((void *) object_ptr) + 4);
  object_ptr->u32_8 = 0;
  return;
}

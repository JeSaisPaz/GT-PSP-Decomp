/* GT PSP EBOOT 0x000f1670 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f1670(Arg0Object_9f0d4a *object)
{
  LocalView_p2_b03_00_000f1670_ptr *object_ptr;
  s32 state;
  object_ptr = FUN_0035e344(0x828);
  object_ptr->u32_404 = 0;
  object_ptr->u32_80c = 0;
  GT_STORE_P(object_ptr->ptr_810 , gen_tbl_004bfdf0);
  GT_STORE_P(object_ptr->ptr_408 , gen_tbl_004bfba8);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004bfba8);
  object_ptr->u32_81c = 0x12345678;
  GT_STORE_P(object_ptr->ptr_814 , (void *) (&object_ptr->voidptr_408));
  object_ptr->u32_820 = 0;
  GT_STORE_P(object_ptr->ptr_818 , object_ptr);
  object_ptr->u8_824 = 1;
  GT_STORE_P(object->ptr_0 , object_ptr);
  if ((gen_u8_00572128 == '\0') && ((state = FUN_0036041c(gen_arrs8_00572128), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572130 , (GT_PTR32(void) *) gen_tbl_004bfe20);
    FUN_00360494(gen_arru8_00572128);
  }
  GT_STORE_P(object->ptr_4 , gen_arru8_00572130);
  FUN_000f174c();
  return;
}

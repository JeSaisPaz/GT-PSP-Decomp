/* GT PSP EBOOT 0x00279594 - leaf helper */
#include "p3_v10_r5_up49.h"
void p3v10_p3_v10_r5_up49_00279594(Arg0Object_6167f3 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004b2da8);
  FUN_003fc860(((void *) object) + 0x20, object->u32_28);
  if (object->u32_1c != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_1c));
  }
  FUN_00265d68(((void *) object) + 0x18);
  FUN_002740b0(object);
  thunk_FUN_00331254(object, 0x38, 4);
  return;
}

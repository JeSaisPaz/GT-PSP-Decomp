/* GT PSP EBOOT 0x003bfac0 - leaf helper */
#include "p2r5_b14_01.h"
void p2r5_p2r5_b14_01_003bfac0(u32 value, Arg1Object_01b918 *object2, void *value3)
{
  LocalView_p2r5_b14_01_003bfac0_ptr *object_ptr;
  LocalView_p2r5_b14_01_003bfac0_ptr2 *item_ptr;
  (void) value;
  object_ptr = FUN_0035e344(8);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c0f50);
  FUN_422e_0047064c(((void *) object_ptr) + 4, value3);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b14_01_003bfac0_ptr, object2->ptr_0);
  GT_STORE_P(object2->ptr_0 , object_ptr);
  if (item_ptr == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_003bfac0_1, GT_LOAD_P(Vtable_003bfac0_ptr2, item_ptr->ptr_0)->ptr_4)(item_ptr);
  return;
}

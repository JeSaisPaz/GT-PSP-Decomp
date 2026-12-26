/* GT PSP EBOOT 0x003164f4 - leaf helper */
#include "p2r5_b12_00.h"
void p2r5_p2r5_b12_00_003164f4(Arg0Object_88be99 *object)
{
  LocalView_p2r5_b12_00_003164f4_tmp *object_ptr;
  LocalView_p2r5_b12_00_003164f4_ptr *item_ptr;
  object_ptr = FUN_0035e344(0x30);
  FUN_00324d34(object_ptr);
  object_ptr->u8_2c = 1;
  object_ptr->u8_2d = 0;
  GT_STORE_P(object->ptr_0 , object_ptr);
  item_ptr = FUN_0035e344(0x10);
  item_ptr->u32_4 = 1;
  GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004d5310);
  item_ptr->u32_8 = 1;
  GT_STORE_P(item_ptr->ptr_c , object_ptr);
  GT_STORE_P(object->ptr_4 , item_ptr);
  FUN_0038a380(&object->ptr_4, object_ptr, object_ptr);
  return;
}

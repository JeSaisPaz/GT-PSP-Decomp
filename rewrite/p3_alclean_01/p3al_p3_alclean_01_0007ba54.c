/* GT PSP EBOOT 0x0007ba54 - leaf helper */
#include "p3_alclean_01.h"
Arg0Object_303d7f *p3al_p3_alclean_01_0007ba54(Arg0Object_303d7f *object, Arg1Object_8c1689 *value2, u32 value3)
{
  LocalView_p3_alclean_01_0007ba54_ptr *object_ptr;
  LocalView_p3_alclean_01_0007ba54_ptr2 *item_ptr;
  LocalView_p3_alclean_01_0007ba54_tmp *node_ptr;
  u64 result;
  object_ptr = FUN_0035e344(0x60);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004bd218);
  GT_STORE_P(object->ptr_0 , (void *) object_ptr);
  item_ptr = FUN_0035e344(0x10);
  item_ptr->u32_4 = 1;
  item_ptr->u32_8 = 1;
  GT_STORE_P(item_ptr->ptr_c , object_ptr);
  GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004bd258);
  GT_STORE_P(object->ptr_4 , item_ptr);
  FUN_0038a380(&object->ptr_4, object_ptr, object_ptr);
  node_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_0007ba54_ptr, object->ptr_0);
  result = FUN_000814a8(value2->s32_74 + 4, value3);
  node_ptr->u64_50 = result;
  FUN_0034a648(((void *) node_ptr) + 0x10);
  return object;
}

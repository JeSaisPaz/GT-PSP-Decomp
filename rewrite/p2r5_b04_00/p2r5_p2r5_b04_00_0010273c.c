/* GT PSP EBOOT 0x0010273c - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_0010273c(Arg0Object_ee6c72 *object, Arg1Object_9b8402 *object2)
{
  u32 result;
  LocalView_p2r5_b04_00_0010273c_tmp2 *object_ptr;
  LocalView_p2r5_b04_00_0010273c_ptr *item_ptr;
  LocalView_p2r5_b04_00_0010273c_tmp3 *node_ptr;
  LocalView_p2r5_b04_00_0010273c_ptr2 *record_ptr;
  u32 call_result;
  FUN_003cf400((LocalView_p2r5_b04_00_NestedView_0010273c_4 *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)) + 0x1c), GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_3, GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0)->ptr_48)->u32_4);
  FUN_70d5_001059b8((LocalView_p2r5_b04_00_NestedView_0010273c_4 *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)) + 0x28), GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_3, GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0)->ptr_48)->u32_28);
  GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)->u32_3c = 3;
  GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)->u32_44 = 0x7f7fffff;
  GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)->u32_40 = GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)->u32_40 | 0x20000;
  FUN_003cf1d4((LocalView_p2r5_b04_00_NestedView_0010273c_4 *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)) + 0x48), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0)) + 0x48)))) + 4)));
  *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)) + 0x5c)) = (*((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)) + 0x5c))) | 0x20000;
  FUN_003cf1d4((LocalView_p2r5_b04_00_NestedView_0010273c_4 *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)) + 100), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0)) + 0x48)))) + 0xc)));
  FUN_003cf1d4((LocalView_p2r5_b04_00_NestedView_0010273c_4 *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)) + 0x80), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0)) + 0x48)))) + 8)));
  FUN_8cdc_003cf400((LocalView_p2r5_b04_00_NestedView_0010273c_4 *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0)) + 0x9c), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0)) + 0x48)))) + 0x10)));
  FUN_8cdc_001059b8(((LocalView_p2r5_b04_00_0010273c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0) + 0xa8)), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r5_b04_00_NestedView_0010273c_1 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0) + 0x48)))))) + 0x2c)));
  FUN_003cf1d4(((LocalView_p2r5_b04_00_0010273c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0) + 200)), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r5_b04_00_NestedView_0010273c_1 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0) + 0x48)))))) + 0x14)));
  FUN_8cdc_003cf400(((LocalView_p2r5_b04_00_0010273c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0) + 0xe4)), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r5_b04_00_NestedView_0010273c_1 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0) + 0x48)))))) + 4)));
  object_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0);
  result = FUN_003ced68(*((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r5_b04_00_NestedView_0010273c_1 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0) + 0x48)))))) + 0x34)), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r5_b04_00_NestedView_0010273c_1 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0) + 0x48)))))) + 0x28)));
  FUN_8cdc_001059b8(((void *) object_ptr) + 0xf0, result);
  FUN_8cdc_003cf400(((LocalView_p2r5_b04_00_0010273c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0) + 0x110)), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r5_b04_00_NestedView_0010273c_1 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0) + 0x48)))))) + 0x10)));
  object_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0);
  call_result = FUN_003ced68(*((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r5_b04_00_NestedView_0010273c_1 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0) + 0x48)))))) + 0x3c)), *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r5_b04_00_NestedView_0010273c_1 *) ((void *) GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0) + 0x48)))))) + 0x2c)));
  FUN_8cdc_001059b8(((void *) object_ptr) + 0x11c, call_result);
  object_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, object->ptr_0);
  GT_STORE_P(object_ptr->ptr_14 , GT_LOAD_P(LocalView_p2r5_b04_00_NestedView_0010273c_1, object2->ptr_0));
  node_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp3, object2->ptr_4);
  record_ptr = (void *) (&object_ptr->ptr_18);
  if (((void *) node_ptr) == GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_ptr2, object_ptr->ptr_18))
  {
    return;
  }
  if (node_ptr == 0)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp3, record_ptr->ptr_0);
  }
  else
  {
    node_ptr->s32_4 = node_ptr->s32_4 + 1;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp3, record_ptr->ptr_0);
  }
  if (item_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, item_ptr->ptr_4);
    GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1));
    if (object_ptr != ((void *) 1))
    {
      GT_STORE_P(record_ptr->ptr_0 , node_ptr);
      return;
    }
    GT_LOAD_FN(Vcall_0010273c_1, GT_LOAD_P(Vtable_0010273c_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010273c_tmp2, item_ptr->ptr_8);
    GT_STORE_P(item_ptr->ptr_8 , ((void *) object_ptr) + (-1));
    if (object_ptr != ((void *) 1))
    {
      GT_STORE_P(record_ptr->ptr_0 , node_ptr);
      return;
    }
    GT_LOAD_FN(Vcall_0010273c_1, GT_LOAD_P(Vtable_0010273c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
  }
  GT_STORE_P(record_ptr->ptr_0 , node_ptr);
  return;
}

/* GT PSP EBOOT 0x003d1f20 - leaf helper */
#include "p2r7_b15_00.h"
u32 p2r7_p2r7_b15_00_003d1f20(VtableObject_p2r7_b15_00_004c13f8 *object, void *value2, VtableObject_p2r7_b15_00_004c13f8 *object3, void *value4)
{
  LocalView_p2r7_b15_00_003d1f20_tmp *object_ptr;
  LocalView_p2r7_b15_00_003d1f20_ptr *item_ptr;
  LocalView_p2r7_b15_00_003d1f20_tmp2 *node_ptr;
  u32 word;
  u32 value;
  void *aux_ptr;
  value = 0;
  aux_ptr = GT_LOAD_P(void, object3->voidptr_0);
  word = object3->u32_4;
  if (object->s32_0 != 0)
  {
    FUN_a7cb_00330888(object->s32_0 + 0x6c);
    object_ptr = FUN_003d1d54(object->s32_0, value2);
    if (((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + 0x98)) != object_ptr)
    {
      if (object_ptr->s8_14 == '\0')
      {
        if ((word & 1) != 0)
        {
          aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (value4 + (((s32) word) >> 1)))), aux_ptr);
        }
        value = 1;
        ((FnPtr_003d1f20_ptr2_0) aux_ptr)((((s32) word) >> 1) + value4);
      }
      else
      {
        item_ptr = FUN_0035e344(0x14);
        GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c15f8);
        GT_STORE_P(item_ptr->ptr_8 , value4);
        item_ptr->u32_10 = word;
        GT_STORE_P(item_ptr->ptr_c , aux_ptr);
        item_ptr->u32_4 = 0;
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r7_b15_00_003d1f20_ptr, object_ptr->ptr_1c);
        GT_STORE_P(object_ptr->ptr_1c , item_ptr);
        if (node_ptr == 0)
        {
          GT_STORE_P(object_ptr->ptr_18 , item_ptr);
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_4 , item_ptr);
        }
        item_ptr->u32_4 = 0;
        value = 1;
        object_ptr->s32_20 = object_ptr->s32_20 + 1;
      }
    }
    FUN_003b8fa0(object);
  }
  return value;
}

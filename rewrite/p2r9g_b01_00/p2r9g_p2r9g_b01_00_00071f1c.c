/* GT PSP EBOOT 0x00071f1c - leaf helper */
#include "p2r9g_b01_00.h"
void p2r9g_p2r9g_b01_00_00071f1c(Arg0Object_d5b0da *object)
{
  u8 word;
  LocalView_p2r9g_b01_00_00071f1c_tmp *object_ptr;
  LocalView_p2r9g_b01_00_00071f1c_tmp2 *item_ptr;
  LocalView_p2r9g_b01_00_00071f1c_ptr *node_ptr;
  LocalView_p2r9g_b01_00_00071f1c_ptr2 *record_ptr;
  void *aux_ptr;
  void *temp_ptr;
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_82c);
  item_ptr = temp_ptr;
  if (temp_ptr == ((void *) ((__INTPTR_TYPE__) 5)))
    goto label_1;
  object_ptr = (LocalView_p2r9g_b01_00_00071f1c_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) object)[(((s32) ((__INTPTR_TYPE__) temp_ptr)) * 2) + 0x20c]);
  node_ptr = (LocalView_p2r9g_b01_00_00071f1c_ptr *) (((u8 *) (((void *) object) + ((((s32) ((__INTPTR_TYPE__) temp_ptr)) * 2) * 4))) + 2096);
  if ((((object_ptr->u16_26 & 1) == 0) || ((object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) object_ptr) + ((s32) ((1 - ((u32) object_ptr->u8_25)) * 8)))) + 0x14))), object_ptr == 0))) || ((object_ptr->u32_18 & 1) == 0))
    goto label_1;
  GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0)->u32_24 = GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0)->u32_24 & 0xfffeffff;
  object_ptr = (void *) GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0);
  temp_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) object_ptr) + ((s32) ((1 - ((u32) object_ptr->u8_25)) * 8)))) + 0x14)));
  if (temp_ptr == 0)
  {
    word = object_ptr->u8_25;
    label_2:
    object_ptr = (LocalView_p2r9g_b01_00_00071f1c_tmp *) (((u8 *) (((void *) object_ptr) + (((u32) word) * 8))) + 0x10);

    record_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    if (record_ptr == 0)
    {
      label_3:
      item_ptr = (void *) GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0);

    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00071f1c_tmp2, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00071f1c_1, GT_LOAD_P(Vtable_00071f1c_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00071f1c_tmp2, record_ptr->ptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00071f1c_1, GT_LOAD_P(Vtable_00071f1c_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr);
          goto label_3;
        }
        item_ptr = (void *) GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0);
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0);
      }
    }
    item_ptr->s8_25 = '\x01' - item_ptr->s8_25;
    FUN_000718c0(GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0));
    if (((s32) object->u32_82c) < 5)
    {
      object->u32_82c = object->u32_82c + 1;
    }
  }
  else
  {
    item_ptr = temp_ptr;
    if ((-1) < (item_ptr->s32_18 << 0x1e))
    {
      word = object_ptr->u8_25;
      goto label_2;
    }
    object_ptr = (LocalView_p2r9g_b01_00_00071f1c_tmp *) ((((u8 *) object_ptr) + ((s32) ((1 - ((u32) object_ptr->u8_25)) * 8))) + 0x10);
    node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    if ((node_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00071f1c_tmp2, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b01_00_00071f1c_tmp2 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_00071f1c_1, GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00071f1c_tmp2, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9g_b01_00_00071f1c_tmp2 *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00071f1c_1, GT_LOAD_P(Vtable_00071f1c_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
      }
    }
    FUN_00067b1c(object->u32_0);
  }
  FUN_00067af8(object->u32_0);
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_82c);
  label_1:
  if (item_ptr == 0)
  {
    return;
  }

  FUN_00071db0(object, (Arg0Object_d5b0da *) ((((u8 *) object) + ((((s32) ((__INTPTR_TYPE__) ((LocalView_p2r9g_b01_00_00071f1c_tmp2 *) (((u8 *) item_ptr) + (-1))))) * 2) * 4)) + 2096));
  return;
}

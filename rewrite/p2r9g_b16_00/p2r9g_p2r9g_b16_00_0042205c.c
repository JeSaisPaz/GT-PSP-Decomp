/* GT PSP EBOOT 0x0042205c - leaf helper */
#include "p2r9g_b16_00.h"
LocalView_p2r9g_b16_00_0042205c_ptr2 *p2r9g_p2r9g_b16_00_0042205c(u32 value, Arg1Object_75bf86 *object2, u32 value3)
{
  LocalView_p2r9g_b16_00_0042205c_ptr *object_ptr;
  LocalView_p2r9g_b16_00_0042205c_ptr2 *item_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b16_00_0042205c_ptr3 *node_ptr;
  void *temp_ptr;
  Arg1Object_75bf86 *record_ptr;
  void *call_ptr;
  item_ptr = (void *) FUN_edc6_00257c20(0x18, 4);
  if (((__UINTPTR_TYPE__) (((void *) item_ptr) + 0x10)) != 0)
  {
    FUN_6c6e_0026572c(((void *) item_ptr) + 0x10, ((void *) object2) + 0x10);
    thunk_FUN_1a9a_00257a78(((void *) item_ptr) + 0x14, ((void *) object2) + 0x14);
  }
  item_ptr->u32_c = 0;
  call_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
  temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_c);
  item_ptr->u32_4 = value3;
  GT_STORE_P(item_ptr->ptr_0 , (void *) call_ptr);
  item_ptr->u32_8 = 0;
  if (temp_ptr != 0)
  {
    aux_ptr = (void *) p2r9g_p2r9g_b16_00_0042205c(value, temp_ptr, (s32) ((__INTPTR_TYPE__) item_ptr));
    GT_STORE_P(item_ptr->ptr_c , (void *) aux_ptr);
  }
  object_ptr = (void *) item_ptr;
  for (record_ptr = (void *) GT_LOAD_P(Arg1Object_75bf86, object2->ptr_8); record_ptr != 0; record_ptr = (void *) GT_LOAD_P(Arg1Object_75bf86, record_ptr->ptr_8))
  {
    node_ptr = (void *) FUN_edc6_00257c20(0x18, 4);
    if (((__UINTPTR_TYPE__) (((void *) node_ptr) + 0x10)) != 0)
    {
      FUN_6c6e_0026572c((LocalView_p2r9g_b16_00_0042205c_ptr3 *) (((u8 *) node_ptr) + 16), (Arg1Object_75bf86 *) (((u8 *) record_ptr) + 16));
      thunk_FUN_1a9a_00257a78((LocalView_p2r9g_b16_00_0042205c_ptr3 *) (((u8 *) node_ptr) + 20), (Arg1Object_75bf86 *) (((u8 *) record_ptr) + 20));
    }
    node_ptr->u32_c = 0;
    call_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
    temp_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_c);
    GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
    node_ptr->u32_8 = 0;
    GT_STORE_P(node_ptr->ptr_0 , (void *) call_ptr);
    GT_STORE_P(object_ptr->ptr_8 , (void *) node_ptr);
    if (temp_ptr != 0)
    {
      aux_ptr = (void *) p2r9g_p2r9g_b16_00_0042205c(value, temp_ptr, (s32) ((__INTPTR_TYPE__) node_ptr));
      GT_STORE_P(node_ptr->ptr_c , (void *) aux_ptr);
    }
    object_ptr = (void *) node_ptr;
  }

  return item_ptr;
}

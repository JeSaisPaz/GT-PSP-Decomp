/* GT PSP EBOOT 0x002fdd1c - leaf helper */
#include "p2r9g_b11_01.h"
LocalView_p2r9g_b11_01_002fdd1c_ptr *p2r9g_p2r9g_b11_01_002fdd1c(Arg0Object_490dc3 *object, Arg1Object_ef7821 *object2, u32 value3, s32 value4, u32 value5, u32 value6, Arg6Object_5f8e73 *object7, u32 value8, u32 value9, u32 value10, Arg6Object_5f8e73 *object11, Arg6Object_5f8e73 *object12)
{
  LocalView_p2r9g_b11_01_002fdd1c_tmp *object_ptr;
  LocalView_p2r9g_b11_01_002fdd1c_ptr *item_ptr;
  u32 word;
  LocalView_p2r9g_b11_01_002fdd1c_tmp3 *node_ptr;
  u32 value;
  u16 *aux_ptr;
  aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdd1c_tmp, object2->ptr_0);
  if (aux_ptr == 0)
  {
    aux_ptr = (void *) FUN_cd02_002fd804(object, value4, value8);
    GT_STORE_P(object2->ptr_0 , (void *) aux_ptr);
    if (aux_ptr != 0)
    {
      if (((*aux_ptr) & 1) == 0)
      {
        FUN_002fd154(aux_ptr, object);
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdd1c_tmp, object2->ptr_0);
      }
      goto label_1;
    }
    object_ptr = (void *) FUN_002fd934(object, value4, value8);
    GT_STORE_P(object2->ptr_0 , (void *) object_ptr);
    if (object_ptr != 0)
    {
      node_ptr = (LocalView_p2r9g_b11_01_002fdd1c_tmp3 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdd1c_tmp3, object->ptr_0)) + (value4 * 0xf0));
      object_ptr->u16_6 = node_ptr->u16_ec;
      node_ptr->s16_ec = (s16) (((u32) ((__UINTPTR_TYPE__) ((LocalView_p2r9g_b11_01_NestedView_002fdd1c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdd1c_tmp, object2->ptr_0)) - object->s32_44)))) >> 3);
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdd1c_tmp, object2->ptr_0);
      goto label_1;
    }
    label_2:
    item_ptr = 0;

  }
  else
  {
    label_1:
    item_ptr = (void *) FUN_002fd1f0(aux_ptr, object, value3, value5, value6, value9, value10);

    if (item_ptr == 0)
    {
      item_ptr = (void *) FUN_002fdb2c(object, value3, value5, value6, value9, value10);
      if (item_ptr == 0)
        goto label_2;
      item_ptr->u16_52 = GT_LOAD_P(LocalView_p2r9g_b11_01_002fdd1c_tmp, object2->ptr_0)->u16_4;
      GT_LOAD_P(LocalView_p2r9g_b11_01_002fdd1c_tmp, object2->ptr_0)->u16_4 = ((s16) ((((s32) ((__INTPTR_TYPE__) item_ptr)) - object->s32_60) >> 2)) * (-0x30c3);
    }
    item_ptr->u8_51 = 1;
    word = object7->u32_0;
    value = object7->u32_4;
    item_ptr->u32_14 = object7->u32_8;
    item_ptr->u32_c = word;
    item_ptr->u32_10 = value;
    word = object11->u32_0;
    value = object11->u32_4;
    item_ptr->u32_20 = object11->u32_8;
    item_ptr->u32_18 = word;
    item_ptr->u32_1c = value;
    word = object12->u32_0;
    value = object12->u32_4;
    item_ptr->u32_8 = object12->u32_8;
    item_ptr->u32_0 = word;
    item_ptr->u32_4 = value;
  }
  return item_ptr;
}

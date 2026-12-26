/* GT PSP EBOOT 0x003adff0 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_003adff0(Arg0Object_ba92bd *object)
{
  Frame_003adff0 frame;
  LocalView_p2_b14_00_003adff0_tmp *object_ptr;
  LocalView_p2_b14_00_003adff0_ptr *item_ptr;
  LocalView_p2_b14_00_003adff0_tmp2 *node_ptr;
  void *aux_ptr;
  Arg0Object_ba92bd *record_ptr;
  LocalView_p2_b14_00_003adff0_ptr3 *owner_ptr;
  u32 *temp_ptr;
  object = GT_LOAD_P(void, object->voidptr_0);
  if (object == 0)
  {
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp, object->ptr_10);
  GT_STORE_P(object->ptr_10 , ((void *) object_ptr) + (-1));
  if ((((void *) object_ptr) + (-1)) != 0)
  {
    return;
  }
  record_ptr = GT_LOAD_P(void, object->voidptr_c);
  object_ptr = FUN_003adf48();
  frame.slot_30[0] = 4;
  node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, object_ptr->ptr_34);
  if (node_ptr == 0)
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
    label_1:
    item_ptr = FUN_003add0c(aux_ptr, object_ptr->u32_28, frame.slot_30, gen_code_003adb40);

    node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, item_ptr->ptr_0);
    GT_STORE_P(object_ptr->ptr_34 , node_ptr);
  }
  else
    if (node_ptr->s32_10 != 4)
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
    goto label_1;
  }
  if (record_ptr == 0)
  {
    record_ptr = GT_LOAD_P(void, object->voidptr_0);
  }
  else
  {
    node_ptr->s32_1c = node_ptr->s32_1c + (-1);
    record_ptr->u32_0 = node_ptr->u32_c;
    GT_STORE_P(node_ptr->ptr_c , (void *) record_ptr);
    record_ptr = GT_LOAD_P(void, object->voidptr_0);
  }
  object->u32_c = 0;
  if ((record_ptr != 0) && ((object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp, record_ptr->ptr_10), GT_STORE_P(record_ptr->ptr_10 , ((void *) object_ptr) + (-1)), (((void *) object_ptr) + (-1)) == 0)))
  {
    owner_ptr = GT_LOAD_P(void, record_ptr->voidptr_c);
    object_ptr = FUN_003adf48();
    frame.slot_30[0] = 4;
    node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, object_ptr->ptr_34);
    if (node_ptr == 0)
    {
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
      label_2:
      item_ptr = FUN_003add0c(aux_ptr, object_ptr->u32_28, frame.slot_30, gen_code_003adb40);

      node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, item_ptr->ptr_0);
      GT_STORE_P(object_ptr->ptr_34 , node_ptr);
    }
    else
      if (node_ptr->s32_10 != 4)
    {
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
      goto label_2;
    }
    if (owner_ptr == 0)
    {
      owner_ptr = GT_LOAD_P(void, record_ptr->voidptr_0);
    }
    else
    {
      node_ptr->s32_1c = node_ptr->s32_1c + (-1);
      owner_ptr->u32_0 = node_ptr->u32_c;
      GT_STORE_P(node_ptr->ptr_c , (void *) owner_ptr);
      owner_ptr = GT_LOAD_P(void, record_ptr->voidptr_0);
    }
    record_ptr->u32_c = 0;
    if ((owner_ptr != 0) && ((object_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp, owner_ptr->ptr_10), GT_STORE_P(owner_ptr->ptr_10 , ((void *) object_ptr) + (-1)), (((void *) object_ptr) + (-1)) == 0)))
    {
      temp_ptr = GT_LOAD_P(void, owner_ptr->voidptr_c);
      object_ptr = FUN_003adf48();
      frame.slot_30[0] = 4;
      node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, object_ptr->ptr_34);
      if (node_ptr == 0)
      {
        aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
        label_3:
        item_ptr = FUN_003add0c(aux_ptr, object_ptr->u32_28, frame.slot_30, gen_code_003adb40);

        node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, item_ptr->ptr_0);
        GT_STORE_P(object_ptr->ptr_34 , node_ptr);
      }
      else
        if (node_ptr->s32_10 != 4)
      {
        aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
        goto label_3;
      }
      if (temp_ptr != 0)
      {
        node_ptr->s32_1c = node_ptr->s32_1c + (-1);
        *temp_ptr = node_ptr->u32_c;
        GT_STORE_P(node_ptr->ptr_c , (void *) temp_ptr);
      }
      owner_ptr->u32_c = 0;
      gen_p2_b14_00_003adff0((void *) owner_ptr);
      object_ptr = FUN_003adf48();
      frame.slot_30[0] = 0x14;
      node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, object_ptr->ptr_34);
      if (node_ptr == 0)
      {
        aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
        label_4:
        item_ptr = FUN_003add0c(aux_ptr, object_ptr->u32_28, frame.slot_30, gen_code_003adb40);

        node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, item_ptr->ptr_0);
        GT_STORE_P(object_ptr->ptr_34 , node_ptr);
      }
      else
        if (node_ptr->s32_10 != 0x14)
      {
        aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
        goto label_4;
      }
      if (owner_ptr != 0)
      {
        node_ptr->s32_1c = node_ptr->s32_1c + (-1);
        owner_ptr->u32_0 = node_ptr->u32_c;
        GT_STORE_P(node_ptr->ptr_c , (void *) owner_ptr);
      }
    }
    object_ptr = FUN_003adf48();
    frame.slot_30[0] = 0x14;
    node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, object_ptr->ptr_34);
    if (node_ptr == 0)
    {
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
      label_5:
      item_ptr = FUN_003add0c(aux_ptr, object_ptr->u32_28, frame.slot_30, gen_code_003adb40);

      node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, item_ptr->ptr_0);
      GT_STORE_P(object_ptr->ptr_34 , node_ptr);
    }
    else
      if (node_ptr->s32_10 != 0x14)
    {
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
      goto label_5;
    }
    if (record_ptr != 0)
    {
      node_ptr->s32_1c = node_ptr->s32_1c + (-1);
      record_ptr->u32_0 = node_ptr->u32_c;
      GT_STORE_P(node_ptr->ptr_c , (void *) record_ptr);
    }
  }
  object_ptr = FUN_003adf48();
  frame.slot_30[0] = 0x14;
  node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, object_ptr->ptr_34);
  if (node_ptr == 0)
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
  }
  else
  {
    if (node_ptr->s32_10 == 0x14)
      goto label_6;
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
  }
  item_ptr = FUN_003add0c(aux_ptr, object_ptr->u32_28, frame.slot_30, gen_code_003adb40);
  node_ptr = GT_LOAD_P(LocalView_p2_b14_00_003adff0_tmp2, item_ptr->ptr_0);
  GT_STORE_P(object_ptr->ptr_34 , node_ptr);
  label_6:
  if (object != 0)
  {
    node_ptr->s32_1c = node_ptr->s32_1c + (-1);
    object->u32_0 = node_ptr->u32_c;
    GT_STORE_P(node_ptr->ptr_c , (void *) object);
  }

  return;
}

/* GT PSP EBOOT 0x0015d08c - leaf helper */
#include "p2r5_b05_00.h"
void p2r5_p2r5_b05_00_0015d08c(Arg0Object_08e5c4 *object, Arg1Object_ead1d7 *object2)
{
  u32 word;
  LocalView_p2r5_b05_00_0015d08c_ptr *object_ptr;
  u32 value;
  LocalView_p2r5_b05_00_0015d08c_ptr3 *item_ptr;
  float value_f;
  LocalView_p2r5_b05_00_0015d08c_ptr3 *node_ptr;
  s32 offset;
  u32 *aux_ptr;
  Arg1Object_ead1d7 *record_ptr;
  float scale_f;
  offset = object->u32_8;
  if (offset == 0)
  {
    aux_ptr = ((void *) object2) + 0x30;
    record_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r5_b05_00_0015d08c_ptr3, object->ptr_0)->voidptr_0);
    do
    {
      word = object2->u32_4;
      value = object2->u32_8;
      value_f = object2->f32_c;
      record_ptr->u32_0 = object2->u32_0;
      object2 = ((void *) object2) + 0x10;
      record_ptr->u32_4 = word;
      record_ptr->u32_8 = value;
      record_ptr->f32_c = value_f;
      record_ptr = ((void *) record_ptr) + 0x10;
    }
    while (((void *) object2) != aux_ptr);
    object->u32_c = 1;
    object->u32_8 = 1;
    return;
  }
  node_ptr = GT_LOAD_P(LocalView_p2r5_b05_00_0015d08c_ptr3, object->ptr_0);
  object_ptr = ((void *) node_ptr) + (offset * 4);
  item_ptr = node_ptr;
  if (((void *) node_ptr) < ((void *) object_ptr))
  {
    record_ptr = GT_LOAD_P(Arg1Object_ead1d7, node_ptr->ptr_0);
    scale_f = (float) record_ptr->f32_c;
    while (scale_f <= ((float) object2->f32_c))
    {
      item_ptr = ((void *) item_ptr) + 4;
      if (((void *) object_ptr) <= ((void *) item_ptr))
        goto label_1;
      scale_f = GT_LOAD_P(Arg1Object_ead1d7, item_ptr->ptr_0)->f32_c;
    }

    if (((s32) object->u32_4) <= offset)
    {
      if (node_ptr == item_ptr)
      {
        return;
      }
      if (node_ptr != (((void *) item_ptr) + (-4)))
      {
        object_ptr = (void *) node_ptr;
        do
        {
          node_ptr = (LocalView_p2r5_b05_00_0015d08c_ptr3 *) (((u8 *) object_ptr) + 4);
          object_ptr->s32_0 = object_ptr->s32_4;
          object_ptr = (void *) node_ptr;
        }
        while (((LocalView_p2r5_b05_00_0015d08c_ptr3 *) (((u8 *) item_ptr) + (-4))) != node_ptr);
      }
      GT_STORE_P(node_ptr->ptr_0 , record_ptr);
      aux_ptr = (void *) (((u8 *) object2) + 48);
      do
      {
        word = object2->u32_4;
        value = object2->u32_8;
        value_f = object2->f32_c;
        record_ptr->u32_0 = object2->u32_0;
        object2 = (Arg1Object_ead1d7 *) (((u8 *) object2) + 16);
        record_ptr->u32_4 = word;
        record_ptr->u32_8 = value;
        record_ptr->f32_c = value_f;
        record_ptr = (Arg1Object_ead1d7 *) (((u8 *) record_ptr) + 16);
      }
      while (((void *) object2) != aux_ptr);
      return;
    }
    record_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
    offset = ((u32 *) object_ptr)[-1];
    while (1)
    {
      object_ptr->s32_0 = offset;
      if (((void *) item_ptr) == ((LocalView_p2r5_b05_00_0015d08c_ptr *) (((u8 *) object_ptr) + (-4))))
        break;
      offset = ((u32 *) object_ptr)[-2];
      object_ptr = (LocalView_p2r5_b05_00_0015d08c_ptr *) (((u8 *) object_ptr) + (-4));
    }

    GT_STORE_P(item_ptr->ptr_0 , record_ptr);
    aux_ptr = (void *) (((u8 *) object2) + 48);
    do
    {
      word = object2->u32_4;
      value = object2->u32_8;
      value_f = object2->f32_c;
      record_ptr->u32_0 = object2->u32_0;
      object2 = (Arg1Object_ead1d7 *) (((u8 *) object2) + 16);
      record_ptr->u32_4 = word;
      record_ptr->u32_8 = value;
      record_ptr->f32_c = value_f;
      record_ptr = (Arg1Object_ead1d7 *) (((u8 *) record_ptr) + 16);
    }
    while (((void *) object2) != aux_ptr);
    offset = object->u32_8;
  }
  else
  {
    label_1:
    if (((s32) object->u32_4) <= offset)
    {
      record_ptr = GT_LOAD_P(Arg1Object_ead1d7, node_ptr->ptr_0);
      if (node_ptr != ((LocalView_p2r5_b05_00_0015d08c_ptr3 *) (((u8 *) item_ptr) + (-4))))
      {
        object_ptr = (void *) node_ptr;
        do
        {
          node_ptr = (void *) (((u8 *) object_ptr) + 4);
          object_ptr->s32_0 = object_ptr->s32_4;
          object_ptr = (void *) node_ptr;
        }
        while (((LocalView_p2r5_b05_00_0015d08c_ptr3 *) (((u8 *) item_ptr) + (-4))) != node_ptr);
      }
      GT_STORE_P(node_ptr->ptr_0 , record_ptr);
      aux_ptr = (void *) (((Arg1Object_ead1d7 *) ((void *) object2 + 0x30)));
      do
      {
        word = object2->u32_4;
        value = object2->u32_8;
        value_f = object2->f32_c;
        record_ptr->u32_0 = object2->u32_0;
        object2 = ((Arg1Object_ead1d7 *) ((void *) object2 + 0x10));
        record_ptr->u32_4 = word;
        record_ptr->u32_8 = value;
        record_ptr->f32_c = value_f;
        record_ptr = ((void *) record_ptr) + 4;
      }
      while (((void *) object2) != aux_ptr);
      return;
    }

    aux_ptr = (void *) (((Arg1Object_ead1d7 *) ((void *) object2 + 0x30)));
    record_ptr = GT_LOAD_P(Arg1Object_ead1d7, item_ptr->ptr_0);
    do
    {
      word = object2->u32_4;
      value = object2->u32_8;
      value_f = object2->f32_c;
      record_ptr->u32_0 = object2->u32_0;
      object2 = ((Arg1Object_ead1d7 *) ((void *) object2 + 0x10));
      record_ptr->u32_4 = word;
      record_ptr->u32_8 = value;
      record_ptr->f32_c = value_f;
      record_ptr = ((void *) record_ptr) + 4;
    }
    while (((void *) object2) != aux_ptr);
    offset = object->u32_8;
  }
  object->u32_c = offset + 1;
  object->u32_8 = offset + 1;
  return;
}

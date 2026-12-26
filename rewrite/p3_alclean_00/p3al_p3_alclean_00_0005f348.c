/* GT PSP EBOOT 0x0005f348 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_0005f348(Arg0Object_82a06e *value, u32 value2, u32 value3)
{
  Frame_0005f348 frame;
  s32 offset;
  LocalView_p3_alclean_00_0005f348_ptr *object_ptr;
  LocalView_p3_alclean_00_0005f348_ptr2 *item_ptr;
  LocalView_p3_alclean_00_0005f348_ptr3 *node_ptr;
  offset = FUN_0015e4fc(&value->u32_44bc);
  if (offset != 0)
  {
    return;
  }
  node_ptr = (void *) (&value->ptr_44c0);
  frame.slot_40 = value2;
  frame.slot_3c = value3;
  FUN_0015f418(&frame.slot_38, &frame.slot_40);
  item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34);
  value->u32_44bc = frame.slot_38;
  if (((void *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34)) != GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr3, value->ptr_44c0))
  {
    if (GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34))[1] = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34))[1] + 1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, node_ptr->ptr_0);
    if (object_ptr == 0)
    {
      label_1:
      GT_STORE_P(node_ptr->ptr_0 , item_ptr);

    }
    else
    {
      offset = object_ptr->s32_4;
      object_ptr->s32_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0005f348_1, GT_LOAD_P(Vtable_0005f348_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_0005f348_1, GT_LOAD_P(Vtable_0005f348_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_1;
        }
        GT_STORE_P(node_ptr->ptr_0 , item_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34));
      }
    }
  }
  item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_2c);
  node_ptr = (void *) (&value->ptr_44c8);
  value->u32_44c4 = frame.slot_30;
  if (((void *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_2c)) != GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr3, value->ptr_44c8))
  {
    if (GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_2c) == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, node_ptr->ptr_0);
    }
    else
    {
      ((u32 *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_2c))[1] = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_2c))[1] + 1;
      object_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, node_ptr->ptr_0);
    }
    if (object_ptr == 0)
    {
      label_2:
      GT_STORE_P(node_ptr->ptr_0 , item_ptr);

    }
    else
    {
      offset = object_ptr->s32_4;
      object_ptr->s32_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0005f348_1, GT_LOAD_P(Vtable_0005f348_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_0005f348_1, GT_LOAD_P(Vtable_0005f348_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_2;
        }
        GT_STORE_P(node_ptr->ptr_0 , item_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_2c));
      }
    }
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_2c);
  }
  if (item_ptr != 0)
  {
    offset = item_ptr->s32_4;
    item_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34);
      goto label_3;
    }
    GT_LOAD_FN(Vcall_0005f348_1, GT_LOAD_P(Vtable_0005f348_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    offset = item_ptr->s32_8;
    item_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34);
      goto label_3;
    }
    GT_LOAD_FN(Vcall_0005f348_1, GT_LOAD_P(Vtable_0005f348_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
  }
  item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005f348_ptr2, frame.slot_34);
  label_3:
  if ((item_ptr != 0) && ((offset = item_ptr->s32_4, item_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0005f348_1, GT_LOAD_P(Vtable_0005f348_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    offset = item_ptr->s32_8;
    item_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0005f348_1, GT_LOAD_P(Vtable_0005f348_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }

  return;
}

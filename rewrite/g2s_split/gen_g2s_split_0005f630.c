/* GT PSP EBOOT 0x0005f630 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0005f630(Arg0Object_9452db *value, u32 value2)
{
  Frame_0005f630 frame;
  s32 offset;
  LocalView_g2s_split_0005f630_ptr *object_ptr;
  LocalView_g2s_split_0005f630_ptr2 *item_ptr;
  LocalView_g2s_split_0005f630_ptr3 *node_ptr;
  offset = FUN_0015e4fc(&value->u32_4508);
  if (offset != 0)
  {
    return;
  }
  node_ptr = (void *) (&value->ptr_450c);
  frame.slot_3c = 0;
  frame.slot_40 = value2;
  FUN_0015f418(&frame.slot_38, &frame.slot_40);
  item_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34);
  value->u32_4508 = frame.slot_38;
  if (((void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34)) != GT_LOAD_P(LocalView_g2s_split_0005f630_ptr3, value->ptr_450c))
  {
    if (GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34))[1] = ((u32 *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34))[1] + 1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, node_ptr->ptr_0);
    if (object_ptr == 0)
    {
      label_1:
      GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);

    }
    else
    {
      offset = object_ptr->s32_4;
      object_ptr->s32_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0005f630_1, GT_LOAD_P(Vtable_0005f630_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_0005f630_1, GT_LOAD_P(Vtable_0005f630_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_1;
        }
        GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34));
      }
    }
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_2c);
  node_ptr = (void *) (&value->ptr_4514);
  value->u32_4510 = frame.slot_30;
  if (((void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_2c)) != GT_LOAD_P(LocalView_g2s_split_0005f630_ptr3, value->ptr_4514))
  {
    if (GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_2c) == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, node_ptr->ptr_0);
    }
    else
    {
      ((u32 *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_2c))[1] = ((u32 *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_2c))[1] + 1;
      object_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, node_ptr->ptr_0);
    }
    if (object_ptr == 0)
    {
      label_2:
      GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);

    }
    else
    {
      offset = object_ptr->s32_4;
      object_ptr->s32_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0005f630_1, GT_LOAD_P(Vtable_0005f630_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_0005f630_1, GT_LOAD_P(Vtable_0005f630_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_2;
        }
        GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_2c));
      }
    }
    item_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_2c);
  }
  if (item_ptr != 0)
  {
    offset = item_ptr->s32_4;
    item_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34);
      goto label_3;
    }
    GT_LOAD_FN(Vcall_0005f630_1, GT_LOAD_P(Vtable_0005f630_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    offset = item_ptr->s32_8;
    item_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34);
      goto label_3;
    }
    GT_LOAD_FN(Vcall_0005f630_1, GT_LOAD_P(Vtable_0005f630_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_g2s_split_0005f630_ptr2, frame.slot_34);
  label_3:
  if ((item_ptr != 0) && ((offset = item_ptr->s32_4, item_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0005f630_1, GT_LOAD_P(Vtable_0005f630_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    offset = item_ptr->s32_8;
    item_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0005f630_1, GT_LOAD_P(Vtable_0005f630_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }

  return;
}

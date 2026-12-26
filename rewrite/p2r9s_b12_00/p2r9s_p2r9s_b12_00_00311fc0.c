/* GT PSP EBOOT 0x00311fc0 - leaf helper */
#include "p2r9s_b12_00.h"
s32 p2r9s_p2r9s_b12_00_00311fc0(u32 value, Arg1Object_14a8ed *value2)
{
  Frame_00311fc0 frame;
  u8 word;
  u16 data_word;
  s8 state;
  s32 offset;
  LocalView_p2r9s_b12_00_00311fc0_ptr *object_ptr;
  u32 status;
  u32 delta;
  u32 distance;
  LocalView_p2r9s_b12_00_00311fc0_ptr2 *item_ptr;
  u32 *aux_ptr;
  u32 stride;
  u32 mode;
  s32 amount;
  LocalView_p2r9s_b12_00_00311fc0_ptr4 *node_ptr;
  u32 adjustment;
  (void) value;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00311fc0_ptr4, value2->ptr_28);
  distance = GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_00311fc0_1, value2->ptr_8)->u32_b8;
  if (value2->s32_20 != 0)
  {
    value2->u32_4 = 0xf;
    return -1;
  }
  delta = value2->u32_2c;
  if (distance < value2->u32_2c)
  {
    delta = distance;
  }
  offset = FUN_00308880(value2);
  if (offset < 0)
  {
    return offset;
  }
  distance = delta;
  if (node_ptr == 0)
  {
    distance = 0x800;
    if (delta != 0)
    {
      distance = delta;
    }
    node_ptr = (void *) FUN_00311490(distance, 1);
    if (node_ptr == 0)
      goto label_1;
    value2->u8_30 = 1;
  }
  GT_STORE_P(value2->ptr_28 , (void *) node_ptr);
  if (distance < 0x40)
    goto label_1;
  frame.slot_5c = 0x40;
  GT_STORE_P(frame.slot_60 , (void *) node_ptr);
  offset = FUN_00308650(value2, &frame.slot_60);
  if (offset < 0)
    goto label_2;
  delta = node_ptr->u32_0;
  if (delta == 0x4c434150)
  {
    label_3:
    word = 1;

  }
  else
  {
    if (delta < 0x4c434151)
    {
      if (delta != 0x42434150)
      {
        label_4:
        FUN_0030871c(value2);

        value2->u32_4 = 2;
        return -1;
      }
    }
    else
    {
      if (delta == 0x50414342)
        goto label_3;
      if (delta != 0x5041434c)
        goto label_4;
    }
    offset = 0;
    item_ptr = (void *) node_ptr;
    do
    {
      offset = offset + 1;
      delta = item_ptr->u32_4;
      item_ptr->s8_5 = (s8) (delta >> 0x10);
      item_ptr->s8_6 = (s8) (delta >> 8);
      item_ptr->s8_7 = (s8) delta;
      item_ptr->s8_4 = (s8) (delta >> 0x18);
      item_ptr = (void *) (&item_ptr->s8_4);
    }
    while (offset != 7);
    offset = 0;
    item_ptr = ((void *) node_ptr) + 0x20;
    do
    {
      offset = offset + 1;
      delta = item_ptr->u32_0;
      item_ptr->s8_1 = (s8) (delta >> 0x10);
      item_ptr->s8_2 = (s8) (delta >> 8);
      item_ptr->s8_3 = (s8) delta;
      item_ptr->s8_0 = (s8) (delta >> 0x18);
      item_ptr = (void *) (&item_ptr->s8_4);
    }
    while (offset != 7);
    word = 0;
    delta = node_ptr->u32_3c;
    node_ptr->s8_3c = (s8) (delta >> 0x18);
    node_ptr->s8_3f = (s8) delta;
    node_ptr->s8_3d = (s8) (delta >> 0x10);
    node_ptr->s8_3e = (s8) (delta >> 8);
  }
  delta = node_ptr->u32_3c;
  offset = delta * 0x10;
  adjustment = offset + 0x40;
  if (distance < adjustment)
  {
    if (((u8) value2->s8_30) == '\0')
      goto label_1;
    node_ptr = (void *) FUN_00331e3c(node_ptr, adjustment);
    distance = adjustment;
    if (node_ptr == 0)
      goto label_1;
  }
  GT_STORE_P(frame.slot_68 , (void *) (((void *) node_ptr) + 0x40));
  frame.slot_64 = offset;
  offset = FUN_00308650(value2, &frame.slot_68);
  if (offset < 0)
  {
    label_2:
    FUN_0030871c(value2);

    value2->u32_4 = 5;
    return offset;
  }
  if (word)
  {
    state = ((u8) value2->s8_30);
  }
  else
    if (node_ptr->u32_3c == 0)
  {
    state = ((u8) value2->s8_30);
  }
  else
  {
    stride = 0;
    item_ptr = ((void *) node_ptr) + 0x40;
    do
    {
      data_word = item_ptr->u16_2;
      mode = item_ptr->u32_0;
      item_ptr->s8_2 = (s8) (((u16) data_word) >> 8);
      stride = stride + 1;
      item_ptr->s8_0 = (s8) (mode >> 8);
      item_ptr->s8_1 = (s8) mode;
      item_ptr->s8_3 = (s8) data_word;
      mode = item_ptr->u32_4;
      item_ptr->s8_6 = (s8) (mode >> 8);
      item_ptr->s8_7 = (s8) mode;
      item_ptr->s8_4 = (s8) (mode >> 0x18);
      item_ptr->s8_5 = (s8) (mode >> 0x10);
      mode = item_ptr->u32_8;
      item_ptr->s8_a = (s8) (mode >> 8);
      item_ptr->s8_b = (s8) mode;
      item_ptr->s8_8 = (s8) (mode >> 0x18);
      item_ptr->s8_9 = (s8) (mode >> 0x10);
      mode = item_ptr->u32_c;
      item_ptr->s8_d = (s8) (mode >> 0x10);
      item_ptr->s8_e = (s8) (mode >> 8);
      item_ptr->s8_f = (s8) mode;
      item_ptr->s8_c = (s8) (mode >> 0x18);
      item_ptr = ((void *) item_ptr) + 0x10;
    }
    while (stride < node_ptr->u32_3c);
    state = ((u8) value2->s8_30);
  }
  GT_STORE_P(frame.slot_58 , (void *) value2);
  frame.slot_4c = word;
  if (state != '\0')
  {
    GT_STORE_P(frame.slot_40 , 0);
    frame.slot_3c = 0;
    frame.slot_54 = distance;
    GT_STORE_P(frame.slot_50 , (void *) node_ptr);
    frame.slot_38 = distance;
    if (node_ptr->u32_3c != 0)
    {
      item_ptr = (LocalView_p2r9s_b12_00_00311fc0_ptr2 *) (((u8 *) node_ptr) + 64);
      stride = 0;
      do
      {
        if (value2->s32_38 < 0)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00311fc0_ptr, value2->ptr_34);
        }
        else
        {
          object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00311fc0_ptr, value2->ptr_34)) + (((u32) ((u16) item_ptr->u32_0)) * 8));
        }
        mode = stride + 1;
        frame.slot_48 = stride;
        GT_STORE_P(frame.slot_44 , (void *) item_ptr);
        if (object_ptr == 0)
        {
          label_5:
          frame.slot_54 = (frame.slot_54 + item_ptr->u32_4) + item_ptr->u32_c;

          status = node_ptr->u32_3c;
        }
        else
        {
          if (((GenCode ) GT_LOAD_FN(Vcall_00311fc0_1, object_ptr->ptr_0)) == 0)
            goto label_5;
          offset = GT_LOAD_FN(Vcall_00311fc0_1, object_ptr->ptr_0)(object_ptr->u32_4, &frame.slot_58, 1);
          if (offset < 0)
            goto label_6;
          status = node_ptr->u32_3c;
        }
        item_ptr = (LocalView_p2r9s_b12_00_00311fc0_ptr2 *) (((u8 *) item_ptr) + 16);
        stride = mode;
      }
      while (mode < status);
    }
    stride = frame.slot_54;
    if (distance != frame.slot_54)
    {
      node_ptr = (void *) FUN_00331e3c(node_ptr, frame.slot_54);
      distance = stride;
      if (node_ptr == 0)
      {
        label_1:
        FUN_0030871c(value2);

        value2->u32_4 = 3;
        return -1;
      }
    }
  }
  GT_STORE_P(frame.slot_40 , (LocalView_p2r9s_b12_00_00311fc0_ptr4 *) ((((u8 *) node_ptr) + ((delta * 4) * 4)) + 64));
  frame.slot_3c = distance - adjustment;
  GT_STORE_P(frame.slot_58 , (void *) value2);
  frame.slot_54 = distance;
  GT_STORE_P(frame.slot_50 , (void *) node_ptr);
  frame.slot_4c = word;
  frame.slot_38 = adjustment;
  if (node_ptr->u32_3c != 0)
  {
    item_ptr = (LocalView_p2r9s_b12_00_00311fc0_ptr2 *) (((u8 *) node_ptr) + 64);
    distance = 0;
    do
    {
      delta = item_ptr->u32_c;
      amount = item_ptr->u32_8 - frame.slot_38;
      offset = FUN_003118bc(value2, amount);
      if (offset < 0)
      {
        FUN_0030871c(value2);
        value2->u32_4 = 5;
        return -1;
      }
      frame.slot_38 = amount + frame.slot_38;
      if (value2->s32_38 < 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00311fc0_ptr, value2->ptr_34);
      }
      else
      {
        object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00311fc0_ptr, value2->ptr_34)) + (((u32) ((u16) item_ptr->u32_0)) * 8));
      }
      adjustment = distance + 1;
      frame.slot_48 = distance;
      GT_STORE_P(frame.slot_44 , (void *) item_ptr);
      if ((object_ptr == 0) || (((GenCode ) GT_LOAD_FN(Vcall_00311fc0_1, object_ptr->ptr_0)) == 0))
      {
        aux_ptr = (u32 *) ((__INTPTR_TYPE__) (((item_ptr->u32_4 - 1) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b12_00_00311fc0_ptr4, frame.slot_40)))) & (~(item_ptr->u32_4 - 1))));
        GT_STORE_P(item_ptr->ptr_8 , (void *) ((void *) aux_ptr));
        frame.slot_3c = frame.slot_3c - (((u8 *) aux_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00311fc0_ptr4, frame.slot_40)));
        GT_STORE_P(frame.slot_40 , (void *) aux_ptr);
        if (frame.slot_3c < delta)
          goto label_1;
        GT_STORE_P(frame.slot_70 , (void *) aux_ptr);
        frame.slot_6c = delta;
        offset = FUN_00308650(value2, &frame.slot_70);
      }
      else
      {
        offset = GT_LOAD_FN(Vcall_00311fc0_1, object_ptr->ptr_0)(object_ptr->u32_4, &frame.slot_58, 0);
      }
      if (offset < 0)
      {
        label_6:
        FUN_0030871c(value2);

        value2->u32_4 = 0x15;
        return -1;
      }
      frame.slot_38 = delta + frame.slot_38;
      item_ptr = (LocalView_p2r9s_b12_00_00311fc0_ptr2 *) (((u8 *) item_ptr) + 16);
      distance = adjustment;
    }
    while (adjustment < node_ptr->u32_3c);
  }
  amount = ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00311fc0_ptr4, frame.slot_40)) - ((u8 *) node_ptr);
  offset = FUN_0030871c(value2);
  if ((-1) < offset)
  {
    return amount;
  }
  if (amount < 0)
  {
    return amount;
  }
  return offset;
}

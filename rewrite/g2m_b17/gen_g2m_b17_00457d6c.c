/* GT PSP EBOOT 0x00457d6c - leaf helper */
#include "g2m_b17.h"
u64 gen_g2m_b17_00457d6c(u32 value, Arg1Object_499816 *object2, Arg2Object_b489ff *object3, s32 value4, u32 *object5, Arg5Object_5c4f79 *value6)
{
  Frame_00457d6c frame;
  LocalView_g2m_b17_00457d6c_ptr *object_ptr;
  LocalView_g2m_b17_00457d6c_ptr2 *item_ptr;
  u32 state;
  u32 status;
  LocalView_g2m_b17_00457d6c_ptr3 *node_ptr;
  s32 mode;
  s8 word;
  u32 flag;
  u32 kind;
  u32 result;
  s32 offset;
  (void) value;
  offset = 0;
  node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_00457d6c_ptr3, object3->ptr_0);
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_00457d6c_ptr, object2->ptr_0);
  kind = object2->s32_4;
  flag = object3->u32_4;
  item_ptr = (void *) FUN_00360c80(value4 + 0x6c);
  frame.slot_50 = 0;
  if (object_ptr == 0)
    goto label_1;
  label_2:
  if (kind == 0xffffffff)
  {
    if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, object_ptr->ptr_8)) < GT_LOAD_P(void, object_ptr->voidptr_c))
    {
      kind = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, object_ptr->ptr_8)->u8_0;
    }
    else
    {
      kind = GT_LOAD_FN(Vcall_00457d6c_1, GT_LOAD_P(Vtable_00457d6c_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr);
    }
    if (kind == 0xffffffff)
    {
      object_ptr = 0;
      status = 0xffffffff;
    }
    else
    {
      status = kind;
    }
  }
  else
  {
    status = kind;
  }

  state = flag;
  result = kind;
  kind = status;
  if (node_ptr == 0)
    goto label_3;
  label_4:
  if (state == 0xffffffff)
  {
    if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, node_ptr->ptr_8)) < GT_LOAD_P(void, node_ptr->voidptr_c))
    {
      state = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, node_ptr->ptr_8)->u8_0;
    }
    else
    {
      state = GT_LOAD_FN(Vcall_00457d6c_1, GT_LOAD_P(Vtable_00457d6c_ptr3, node_ptr->ptr_0)->ptr_24)(node_ptr);
    }
    if (state == 0xffffffff)
    {
      node_ptr = 0;
      flag = 0xffffffff;
    }
    else
    {
      flag = state;
    }
  }
  else
  {
    flag = state;
  }

  do
  {
    if (result != 0xffffffff)
    {
      if (state == 0xffffffff)
        goto label_5;
      label_6:
      if (offset == 2)
      {
        label_7:
        value6->s32_14 = frame.slot_50;

      }
      else
      {
        if (offset == 4)
        {
          frame.slot_50 = frame.slot_50 + (-0x76c);
          goto label_7;
        }
        *object5 = (*object5) | 4;
      }

      status = 0xffffffff;
      if (object_ptr != 0)
      {
        status = kind;
        if (kind == 0xffffffff)
        {
          if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, object_ptr->ptr_8)) < GT_LOAD_P(void, object_ptr->voidptr_c))
          {
            status = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, object_ptr->ptr_8)->u8_0;
          }
          else
          {
            status = GT_LOAD_FN(Vcall_00457d6c_1, GT_LOAD_P(Vtable_00457d6c_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr);
          }
          kind = status;
          if (status == 0xffffffff)
          {
            object_ptr = 0;
            kind = 0xffffffff;
          }
        }
      }
      if (node_ptr == 0)
      {
        flag = 0xffffffff;
      }
      else
        if (flag == 0xffffffff)
      {
        if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, node_ptr->ptr_8)) < GT_LOAD_P(void, node_ptr->voidptr_c))
        {
          flag = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, node_ptr->ptr_8)->u8_0;
        }
        else
        {
          flag = GT_LOAD_FN(Vcall_00457d6c_1, GT_LOAD_P(Vtable_00457d6c_ptr3, node_ptr->ptr_0)->ptr_24)(node_ptr);
        }
        if (flag == 0xffffffff)
        {
          flag = 0xffffffff;
        }
      }
      if (status == 0xffffffff)
      {
        if (flag != 0xffffffff)
          goto label_8;
      }
      else
        if (flag == 0xffffffff)
      {
        return (((u64) kind) << 32) | ((u32) ((__UINTPTR_TYPE__) object_ptr));
      }
      *object5 = (*object5) | 2;
      label_8:
      return (((u64) kind) << 32) | ((u32) ((__UINTPTR_TYPE__) object_ptr));

    }
    if (state == 0xffffffff)
      goto label_6;
    label_5:
    if (offset == 4)
      goto label_6;

    status = 0xffffffff;
    if ((object_ptr != 0) && ((status = (u32) ((s8) kind), kind == 0xffffffff)))
    {
      if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, object_ptr->ptr_8)) < GT_LOAD_P(void, object_ptr->voidptr_c))
      {
        kind = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, object_ptr->ptr_8)->u8_0;
      }
      else
      {
        kind = GT_LOAD_FN(Vcall_00457d6c_1, GT_LOAD_P(Vtable_00457d6c_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr);
      }
      status = (u32) ((s8) kind);
      if (kind == 0xffffffff)
      {
        object_ptr = 0;
        status = 0xffffffff;
      }
    }
    mode = (s32) (*((s8 *) ((((u8 *) item_ptr) + (status & 0xff)) + 0x11d)));
    if (mode == 0)
    {
      mode = GT_LOAD_FN(Vcall_00457d6c_3, GT_LOAD_P(Vtable_00457d6c_ptr2, item_ptr->ptr_0)->ptr_20)(item_ptr, status, 0x2a);
      if (mode != 0x2a)
      {
        *((s8 *) ((((u8 *) item_ptr) + (status & 0xff)) + 0x11d)) = (s8) mode;
        goto label_9;
      }
      word = '*';
    }
    else
    {
      label_9:
      word = (s8) mode;

    }
    if (9 < ((((s32) word) - 0x30U) & 0xff))
      goto label_6;
    frame.slot_50 = ((frame.slot_50 * 10) + ((s32) word)) + (-0x30);
    if (object_ptr != 0)
    {
      if (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, object_ptr->ptr_8))) < ((u32) object_ptr->s32_c))
      {
        GT_STORE_P(object_ptr->ptr_8 , (LocalView_g2m_b17_NestedView_00457d6c_1 *) (((u8 *) GT_LOAD_P(LocalView_g2m_b17_NestedView_00457d6c_1, object_ptr->ptr_8)) + 1));
        kind = 0xffffffff;
      }
      else
      {
        kind = 0xffffffff;
        GT_LOAD_FN(Vcall_00457d6c_2, GT_LOAD_P(Vtable_00457d6c_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr);
      }
    }
    offset = offset + 1;
    if (object_ptr != 0)
      goto label_2;
    label_1:
    result = 0xffffffff;

    state = flag;
    if (node_ptr != 0)
      goto label_4;
    label_3:
    state = 0xffffffff;

  }
  while (1);
}

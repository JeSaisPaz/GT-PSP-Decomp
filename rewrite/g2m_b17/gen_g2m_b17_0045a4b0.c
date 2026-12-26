/* GT PSP EBOOT 0x0045a4b0 - leaf helper */
#include "g2m_b17.h"
u64 gen_g2m_b17_0045a4b0(u32 value, Arg1Object_cd63f9 *object2, Arg2Object_0ea6e2 *object3, Arg3Object_c9b331 *value4, u32 *object5, void *value6)
{
  Frame_0045a4b0 frame;
  s8 state;
  u64 aux_ptr;
  u32 status;
  u32 offset;
  u32 mode;
  s8 flag;
  u32 kind;
  LocalView_g2m_b17_0045a4b0_tmp6 *object_ptr;
  LocalView_g2m_b17_0045a4b0_ptr *item_ptr;
  LocalView_g2m_b17_0045a4b0_tmp7 *node_ptr;
  u32 result;
  u32 word;
  LocalView_g2m_b17_0045a4b0_ptr2 *record_ptr;
  u32 data_word;
  LocalView_g2m_b17_0045a4b0_ptr3 *owner_ptr;
  u64 field_value;
  s32 raw_word;
  u64 temp_ptr;
  data_word = object2->u32_0;
  item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_0045a4b0_ptr, object3->ptr_0);
  word = object2->u32_4;
  result = object3->u32_4;
  GT_STORE_P(frame.slot_4c , (void *) value6);
  status = FUN_003582b0(gen_arrs32_00573478);
  frame.slot_40 = 0;
  frame.slot_3c = 0;
  if ((GT_LOAD_P(LocalView_g2m_b17_0045a4b0_tmp7, value4->ptr_6c)->u32_8 <= status) || ((node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((s32) (status * 4)) + GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b17_0045a4b0_tmp7, value4->ptr_6c)->voidptr_4)))), node_ptr == 0)))
  {
    FUN_1eba_003569fc(&value4->ptr_6c);
  }
  FUN_f5f9_00360c80(((u8 *) value4) + 0x6c);
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_0045a4b0_tmp7, node_ptr->ptr_8);
  GT_STORE_P(frame.slot_84[0] , (LocalView_g2m_b17_0045a4b0_tmp7 *) ((__INTPTR_TYPE__) object_ptr->s32_48));
  GT_STORE_P(frame.slot_84[1] , (LocalView_g2m_b17_0045a4b0_tmp7 *) ((__INTPTR_TYPE__) object_ptr->u32_4c));
  GT_STORE_P(frame.slot_84[2] , (LocalView_g2m_b17_0045a4b0_tmp7 *) ((__INTPTR_TYPE__) object_ptr->u32_50));
  GT_STORE_P(frame.slot_84[3] , (LocalView_g2m_b17_0045a4b0_tmp7 *) ((__INTPTR_TYPE__) object_ptr->u32_54));
  frame.slot_74 = object_ptr->u32_58;
  frame.slot_70 = object_ptr->u32_5c;
  frame.slot_6c = object_ptr->u32_60;
  GT_STORE_P(frame.slot_94 , (void *) item_ptr);
  frame.slot_90 = result;
  GenStoreLE(&frame.slot_8c, 0, 4, (u64) data_word);
  GenStoreLE(&frame.slot_8c, 4, 4, (u64) word);
  temp_ptr = FUN_004584b4(value, &frame.slot_8c, &frame.slot_94, frame.slot_a0, frame.slot_84, 7, value4, object5);
  field_value = temp_ptr;  /* original keeps 0x4584b4 v0/v1 return (0x45a5b8 / 0x45ac44) for the label_1 return paths */
  GenStoreLE(&frame.slot_8c, 4, 4, (u64) ((s32) ((temp_ptr) >> 0x20)));
  owner_ptr = gt_ptr_from_u32((u32) temp_ptr);
  frame.slot_60 = temp_ptr;
  frame.slot_8c = temp_ptr;
  if ((*object5) != 0)
  {
    owner_ptr = (void *) item_ptr;
    goto label_1;
  }
  if (owner_ptr == 0)
  {
    aux_ptr = 0xffffffff00000000;
  }
  else
  {
    aux_ptr = temp_ptr;
    if (((u32) GenLoadLE(&frame.slot_8c, 4, 4)) == (-1))
    {
      if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, owner_ptr->ptr_8)) < GT_LOAD_P(void, owner_ptr->voidptr_c))
      {
        status = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, owner_ptr->ptr_8)->u8_0;
      }
      else
      {
        status = GT_LOAD_FN(Vcall_0045a4b0_1, GT_LOAD_P(Vtable_0045a4b0_ptr3, owner_ptr->ptr_0)->ptr_24)(owner_ptr);
        field_value = frame.slot_8c;
      }
      GenStoreLE(&frame.slot_8c, 4, 4, (u64) ((s32) (((u64) field_value) >> 0x20)));
      GenStoreLE(&frame.slot_8c, 0, 4, (u64) ((u32) field_value));
      field_value = (((u64) status) << 32) | ((u32) frame.slot_8c);
      aux_ptr = ((((u64) status) << 32) | ((u32) ((__UINTPTR_TYPE__) owner_ptr)));
      if (status == 0xffffffff)
      {
        field_value = (((u64) 0xffffffff) << 32) | ((u32) frame.slot_8c);
        aux_ptr = 0xffffffff00000000;
      }
    }
  }
  status = (u32) (((u64) field_value) >> 0x20);
  GenStoreLE(&frame.slot_8c, 0, 4, (u64) ((u32) field_value));
  record_ptr = gt_ptr_from_u32((u32) aux_ptr);
  owner_ptr = 0;
  kind = 0xffffffff;
  if (item_ptr != 0)
  {
    owner_ptr = (void *) item_ptr;
    kind = result;
    if (result == 0xffffffff)
    {
      if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, item_ptr->ptr_8)) < GT_LOAD_P(void, item_ptr->voidptr_c))
      {
        result = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, item_ptr->ptr_8)->u8_0;
      }
      else
      {
        result = GT_LOAD_FN(Vcall_0045a4b0_1, GT_LOAD_P(Vtable_0045a4b0_ptr, item_ptr->ptr_0)->ptr_24)(item_ptr);
      }
      kind = result;
      if (result == 0xffffffff)
      {
        owner_ptr = 0;
        kind = 0xffffffff;
      }
    }
  }
  raw_word = frame.slot_a0[0];
  if (((s32) ((aux_ptr) >> 0x20)) == (-1))
  {
    if (kind != 0xffffffff)
      goto label_2;
    kind = *object5;
  }
  else
    if (kind != 0xffffffff)
  {
    kind = *object5;
  }
  else
  {
    label_2:
    offset = FUN_00331f60(GT_LOAD_P(LocalView_g2m_b17_0045a4b0_tmp7, frame.slot_84[frame.slot_a0[0]]));

    node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_0045a4b0_tmp7, node_ptr->ptr_8);
    flag = -1;
    GT_STORE_P(frame.slot_84[0] , (LocalView_g2m_b17_0045a4b0_tmp7 *) ((__INTPTR_TYPE__) node_ptr->s32_2c));
    GT_STORE_P(frame.slot_84[1] , (LocalView_g2m_b17_0045a4b0_tmp7 *) ((__INTPTR_TYPE__) node_ptr->u32_30));
    GT_STORE_P(frame.slot_84[2] , (LocalView_g2m_b17_0045a4b0_tmp7 *) ((__INTPTR_TYPE__) node_ptr->u32_34));
    GT_STORE_P(frame.slot_84[3] , (LocalView_g2m_b17_0045a4b0_tmp7 *) ((__INTPTR_TYPE__) node_ptr->u32_38));
    frame.slot_74 = node_ptr->u32_3c;
    frame.slot_70 = node_ptr->u32_40;
    frame.slot_6c = node_ptr->u32_44;
    node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_0045a4b0_tmp7, frame.slot_84[raw_word]);
    state = *((s8 *) (((void *) node_ptr) + offset));
    if ((record_ptr != 0) && ((flag = (s8) (((u64) field_value) >> 0x20), status == 0xffffffff)))
    {
      if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, record_ptr->ptr_8)) < GT_LOAD_P(void, record_ptr->voidptr_c))
      {
        status = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, record_ptr->ptr_8)->u8_0;
      }
      else
      {
        status = GT_LOAD_FN(Vcall_0045a4b0_1, GT_LOAD_P(Vtable_0045a4b0_ptr2, record_ptr->ptr_0)->ptr_24)(record_ptr);
      }
      flag = (s8) status;
      if (status == 0xffffffff)
      {
        record_ptr = 0;
        flag = -1;
      }
    }
    if (state == flag)
    {
      frame.slot_48 = FUN_00331f60(node_ptr);
      if (offset < frame.slot_48)
      {
        GT_STORE_P(frame.slot_50 , (void *) (((void *) node_ptr) + offset));
        do
        {
          if (record_ptr == 0)
          {
            kind = 0xffffffff;
          }
          else
            if (status == 0xffffffff)
          {
            if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, record_ptr->ptr_8)) < GT_LOAD_P(void, record_ptr->voidptr_c))
            {
              kind = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, record_ptr->ptr_8)->u8_0;
            }
            else
            {
              kind = GT_LOAD_FN(Vcall_0045a4b0_1, GT_LOAD_P(Vtable_0045a4b0_ptr2, record_ptr->ptr_0)->ptr_24)(record_ptr);
            }
            if (kind == 0xffffffff)
            {
              status = 0xffffffff;
              record_ptr = 0;
            }
            else
            {
              status = kind;
            }
          }
          else
          {
            kind = status;
          }
          mode = 0xffffffff;
          if (owner_ptr != 0)
          {
            if (result == 0xffffffff)
            {
              if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, owner_ptr->ptr_8)) < GT_LOAD_P(void, owner_ptr->voidptr_c))
              {
                result = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, owner_ptr->ptr_8)->u8_0;
              }
              else
              {
                result = GT_LOAD_FN(Vcall_0045a4b0_1, GT_LOAD_P(Vtable_0045a4b0_ptr3, owner_ptr->ptr_0)->ptr_24)(owner_ptr);
              }
              if (result == 0xffffffff)
              {
                owner_ptr = 0;
                mode = 0xffffffff;
              }
              else
              {
                mode = result;
              }
            }
            else
            {
              mode = result;
            }
          }
          if (kind == 0xffffffff)
          {
            if (mode == 0xffffffff)
              break;
          }
          else
            if (mode != 0xffffffff)
            break;
          flag = -1;
          state = GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_5, frame.slot_50)->u32_0;
          if ((record_ptr != 0) && ((flag = (s8) status, status == 0xffffffff)))
          {
            if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, record_ptr->ptr_8)) < GT_LOAD_P(void, record_ptr->voidptr_c))
            {
              status = (u32) (*((u8 *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, record_ptr->ptr_8)));
            }
            else
            {
              status = GT_LOAD_FN(Vcall_0045a4b0_1, GT_LOAD_P(Vtable_0045a4b0_ptr2, record_ptr->ptr_0)->ptr_24)(record_ptr);
            }
            flag = -1;
            if (status == 0xffffffff)
            {
              status = 0xffffffff;
              record_ptr = 0;
            }
            else
            {
              flag = (s8) status;
            }
          }
          if (state != flag)
            break;
          if (record_ptr != 0)
          {
            if (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, record_ptr->ptr_8))) < ((u32) record_ptr->s32_c))
            {
              GT_STORE_P(record_ptr->ptr_8 , (LocalView_g2m_b17_NestedView_0045a4b0_2 *) (((u8 *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, record_ptr->ptr_8)) + 1));
            }
            else
            {
              GT_LOAD_FN(Vcall_0045a4b0_2, GT_LOAD_P(Vtable_0045a4b0_ptr2, record_ptr->ptr_0)->ptr_28)(record_ptr);
            }
            status = 0xffffffff;
          }
          offset = offset + 1;
          GT_STORE_P(frame.slot_50 , (LocalView_g2m_b17_NestedView_0045a4b0_5 *) (((u8 *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_5, frame.slot_50)) + 4));
        }
        while (frame.slot_48 != offset);
      }
      kind = *object5;
      if (frame.slot_48 != offset)
      {
        kind = kind | 4;
        *object5 = kind;
      }
    }
    else
    {
      kind = *object5;
    }
  }
  field_value = (((u64) status) << 32) | ((u32) ((__UINTPTR_TYPE__) record_ptr));
  frame.slot_8c = (((u64) ((u32) GenLoadLE(&frame.slot_8c, 4, 4))) << 32) | ((u32) frame.slot_8c);
  if (kind == 0)
  {
    *((s32 *) (GT_LOAD_P(u8, frame.slot_4c) + 0x18)) = frame.slot_a0[0];
    temp_ptr = ((((u64) status) << 32) | ((u32) ((__UINTPTR_TYPE__) record_ptr)));
    frame.slot_8c = (((u64) ((u32) GenLoadLE(&frame.slot_8c, 4, 4))) << 32) | ((u32) frame.slot_8c);
  }
  label_1:
  kind = (u32) ((temp_ptr) >> 0x20);

  item_ptr = gt_ptr_from_u32((u32) temp_ptr);
  status = 0xffffffff;
  if ((item_ptr != 0) && ((status = kind, kind == 0xffffffff)))
  {
    if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, item_ptr->ptr_8)) < GT_LOAD_P(void, item_ptr->voidptr_c))
    {
      status = (u32) (*((u8 *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, item_ptr->ptr_8)));
    }
    else
    {
      status = GT_LOAD_FN(Vcall_0045a4b0_1, GT_LOAD_P(Vtable_0045a4b0_ptr, item_ptr->ptr_0)->ptr_24)(item_ptr);
    }
    field_value = (((u64) status) << 32) | ((u32) ((__UINTPTR_TYPE__) item_ptr));
    if (status == 0xffffffff)
    {
      field_value = 0xffffffff00000000;
    }
  }
  if (owner_ptr == 0)
  {
    result = 0xffffffff;
  }
  else
    if (result == 0xffffffff)
  {
    if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, owner_ptr->ptr_8)) < GT_LOAD_P(void, owner_ptr->voidptr_c))
    {
      result = (u32) (*((u8 *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045a4b0_2, owner_ptr->ptr_8)));
    }
    else
    {
      result = GT_LOAD_FN(Vcall_0045a4b0_1, GT_LOAD_P(Vtable_0045a4b0_ptr3, owner_ptr->ptr_0)->ptr_24)(owner_ptr);
    }
    if (result == 0xffffffff)
    {
      result = 0xffffffff;
    }
  }
  if (status == 0xffffffff)
  {
    if (result != 0xffffffff)
    {
      return field_value;
    }
    status = *object5;
  }
  else
  {
    if (result == 0xffffffff)
    {
      return field_value;
    }
    status = *object5;
  }
  *object5 = status | 2;
  return field_value;
}

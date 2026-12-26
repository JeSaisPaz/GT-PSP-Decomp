/* GT PSP EBOOT 0x002daba0 - leaf helper */
#include "p2r9g_b11_00.h"
s32 fn_sgxsnd_002daba0(s32 value, u32 value2, s32 value3, s32 value4, u32 value5, void *value6)
{
  Frame_002daba0 frame;
  s16 word;
  u16 result;
  u8 *aux_ptr;
  u16 *temp_ptr;
  LocalView_p2r9g_b11_00_002daba0_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002daba0_ptr3 *item_ptr;
  LocalView_p2r9g_b11_00_002daba0_tmp2 *node_ptr;
  LocalView_p2r9g_b11_00_002daba0_ptr4 *record_ptr;
  LocalView_p2r9g_b11_00_002daba0_ptr5 *owner_ptr;
  LocalView_p2r9g_b11_00_002daba0_ptr6 *target_ptr;
  LocalView_p2r9g_b11_00_002daba0_tmp3 *slot_ptr;
  u32 state;
  u32 data_word;
  void *call_ptr;
  s32 category;
  s32 count;
  u8 *gen_ptr_0053c67c_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_0053c67c);
  frame.slot_40 = value4;
  if ((1 < (value - 3U)) && ((object_ptr = (void *) FUN_002d81cc(value2), object_ptr == 0)))
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      return -2;
    }
    fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0x316, gen_str_0048d06c, value2);
    return -2;
  }
  if (value6 == 0)
  {
    value6 = (void *) fn_sgxres_d518_002d8348(value2, value, value3, frame.slot_40);
  }
  FUN_002d98d8(value2, value6, frame.slot_60);
  /* category: value5 bits 16..23 minus 1, else the bank's category, else the frame's (flag 2) */
  category = ((s32) ((value5 >> 0x10) & 0xff)) - 1;
  if (category < 0)
  {
    if ((-1) < ((s32) value2))
    {
      category = (s32) ((__INTPTR_TYPE__) fn_str_getcategory_002d8d54(value2));
    }
    if (category < 0)
    {
      category = ((frame.slot_60[0] & 2) != 0) ? ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_tmp, frame.slot_58))) : 0;
    }
  }
  call_ptr = (void *) ((__INTPTR_TYPE__) ((category < 0) ? 0 : ((category < 0x20) ? category : 0x1f)));
  data_word = value5;
  if ((frame.slot_60[0] & 0x20) != 0)
  {
    data_word = value5 | 0x40;
    if (frame.slot_48 == 0)
    {
      data_word = value5 & 0xffffffbf;
    }
  }
  state = 0;
  if ((frame.slot_60[0] & 8) != 0)
  {
    state = frame.slot_50;
  }
  if ((frame.slot_60[0] & 4) != 0)
  {
    object_ptr = 0;
    FUN_002e7808();
    if (((s32) state) < 0x80)
    {
      if (((s32) state) < 1)
      {
        slot_ptr = 0;
        if ((-1) < (*((s32 *) (gen_ptr_0053c67c_bytes + 8))))
        {
          slot_ptr = GT_LOAD_P(void, gen_ptr_0053c67c);
        }
        if (slot_ptr != 0)
        {
          word = slot_ptr->s16_12;
          do
          {
            if (((u32) ((s32) word)) == value2)
            {
              if (slot_ptr->s32_14 == value3)
              {
                object_ptr = ((void *) object_ptr) + ((u32) (slot_ptr->s32_18 == frame.slot_40));
                goto label_4;
              }
              node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_tmp2, slot_ptr->ptr_4);
            }
            else
            {
              label_4:
              node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_tmp2, slot_ptr->ptr_4);

            }
            slot_ptr = 0;
            if ((-1) < node_ptr->s32_8)
            {
              slot_ptr = (void *) node_ptr;
            }
            if (slot_ptr == 0)
              break;
            word = slot_ptr->s16_12;
          }
          while (1);
        }
      }
      else
      {
        slot_ptr = 0;
        if ((-1) < (*((s32 *) (gen_ptr_0053c67c_bytes + 8))))
        {
          slot_ptr = GT_LOAD_P(void, gen_ptr_0053c67c);
        }
        if (slot_ptr != 0)
        {
          word = slot_ptr->s16_12;
          while (1)
          {
            if (((u32) ((s32) word)) == value2)
            {
              object_ptr = ((void *) object_ptr) + ((u32) (slot_ptr->u8_1c == state));
            }
            target_ptr = (void *) (&slot_ptr->ptr_4);
            slot_ptr = 0;
            if ((-1) < GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_0)->s32_8)
            {
              slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_0);
            }
            if (slot_ptr == 0)
              break;
            word = slot_ptr->s16_12;
          }

        }
      }
    }
    else
    {
      slot_ptr = 0;
      if ((-1) < (*((s32 *) (gen_ptr_0053c67c_bytes + 8))))
      {
        slot_ptr = GT_LOAD_P(void, gen_ptr_0053c67c);
      }
      while (slot_ptr != 0)
      {
        node_ptr = 0;
        if ((-1) < GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_tmp2, slot_ptr->ptr_4)->s32_8)
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_tmp2, slot_ptr->ptr_4);
        }
        object_ptr = ((void *) object_ptr) + ((u32) (slot_ptr->u8_1c == state));
        slot_ptr = (void *) node_ptr;
      }

    }
    FUN_002e782c();
    frame.slot_3c = -3;
    if (frame.slot_54 <= ((s32) ((__INTPTR_TYPE__) object_ptr)))
      goto label_5;
  }
  FUN_002e7808();
  if ((gen_arru8_0053c7a8[((s32) ((__INTPTR_TYPE__) call_ptr)) * 2] == 0) && (gen_arru8_0053c7ac[((s32) ((__INTPTR_TYPE__) call_ptr)) * 2] == (gen_data_0053c69c + (-1))))
  {
    target_ptr = 0;
    if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053c68c))[2])
    {
      target_ptr = GT_LOAD_P(void, gen_ptr_0053c68c);
    }
    if ((target_ptr != 0) && ((record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_0), ((void *) record_ptr) != target_ptr)))
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_4));
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_4);
      GT_STORE_P(target_ptr->ptr_4 , (void *) target_ptr);
      GT_STORE_P(item_ptr->ptr_0 , (void *) record_ptr);
      GT_STORE_P(target_ptr->ptr_0 , (void *) target_ptr);
    }
  }
  else
  {
    target_ptr = 0;
    if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053c68c))[2])
    {
      target_ptr = GT_LOAD_P(void, gen_ptr_0053c68c);
    }
    if (target_ptr != 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_8);
      do
      {
        if (((s32) ((__INTPTR_TYPE__) object_ptr)) < gen_arru8_0053c7a8[((s32) ((__INTPTR_TYPE__) call_ptr)) * 2])
        {
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_4);
        }
        else
        {
          if (((s32) ((__INTPTR_TYPE__) object_ptr)) <= gen_arru8_0053c7ac[((s32) ((__INTPTR_TYPE__) call_ptr)) * 2])
            break;
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_4);
        }
        target_ptr = 0;
        if ((-1) < record_ptr->s32_8)
        {
          target_ptr = (void *) record_ptr;
        }
        if (target_ptr == 0)
          break;
        object_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_8);
      }
      while (1);
    }
  }
  FUN_002e782c();
  if (target_ptr == 0)
  {
    if ((gen_data_004dbb3c & 2) != 0)
    {
      fn_str_s_s_d_s_ef5f_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048cfe4, 0x39d, gen_str_0048d04c, value2, value3, frame.slot_40);
    }
    frame.slot_3c = -1;
    label_5:
    if ((-1) < ((s32) value2))
    {
      FUN_5ca4_002d8230(value2);
    }

    return frame.slot_3c;
  }
  target_ptr->s32_c = 1;
  target_ptr->s8_11 = (s8) data_word;
  target_ptr->s32_14 = value3;
  target_ptr->s8_1c = (s8) state;
  count = 2;
  target_ptr->s32_18 = frame.slot_40;
  target_ptr->u8_1d = 0xff;
  target_ptr->s16_20 = (s16) ((__INTPTR_TYPE__) call_ptr);
  target_ptr->u16_2c = 0x1000;
  target_ptr->s8_10 = (s8) value;
  target_ptr->s16_12 = (s16) value2;
  target_ptr->u16_24 = 0x1000;
  target_ptr->u16_26 = 0x1000;
  target_ptr->s32_38 = 0;
  target_ptr->u16_2a = 0x1000;
  target_ptr->u16_2e = 0x1000;
  target_ptr->s32_30 = 0;
  target_ptr->s32_34 = 0;
  target_ptr->u8_e9 = 0;
  aux_ptr = (void *) GT_LOAD_P(u8, gen_tbl_004dbbb4[value]);
  GT_STORE_P(target_ptr->ptr_94 , (void *) value6);
  GT_STORE_P(target_ptr->ptr_90 , (void *) aux_ptr);
  record_ptr = (void *) target_ptr;
  owner_ptr = (void *) target_ptr;
  do
  {
    count = count - 1;
    record_ptr->u16_3c = 0;
    record_ptr->u16_3e = 0;
    record_ptr = (LocalView_p2r9g_b11_00_002daba0_ptr4 *) (((u8 *) record_ptr) + 0x1a);
    owner_ptr->u8_8a = 0;
    owner_ptr->u8_8b = 0;
    owner_ptr = (LocalView_p2r9g_b11_00_002daba0_ptr5 *) (((u8 *) owner_ptr) + 2);
  }
  while ((-1) < count);
  if ((((s32) value2) < 0) || ((temp_ptr = (void *) fn_str_getbankptr_002d7d58(value2), temp_ptr == 0)))
  {
    record_ptr = ((void *) target_ptr) + 0xa8;
    count = 3;
    do
    {
      count = count - 1;
      record_ptr->u16_0 = 0xffff;
      record_ptr = (LocalView_p2r9g_b11_00_002daba0_ptr4 *) (((u8 *) record_ptr) + 2);
    }
    while ((-1) < count);
  }
  else
  {
    object_ptr = 0;
    record_ptr = (LocalView_p2r9g_b11_00_002daba0_ptr4 *) (((u8 *) target_ptr) + 168);
    do
    {
      object_ptr = (LocalView_p2r9g_b11_00_002daba0_tmp *) (((u8 *) object_ptr) + 1);
      record_ptr->u16_0 = *temp_ptr;
      temp_ptr = (u16 *) (((u8 *) temp_ptr) + 2);
      record_ptr = (LocalView_p2r9g_b11_00_002daba0_ptr4 *) (((u8 *) record_ptr) + 2);
    }
    while (((u32) ((__UINTPTR_TYPE__) object_ptr)) < 4);
  }
  target_ptr->u16_22 = 0xffff;
  target_ptr->s32_98 = 0;
  target_ptr->s32_9c = 0;
  target_ptr->s32_a0 = 0;
  target_ptr->s32_a4 = 0;
  target_ptr->s32_b0 = 0;
  target_ptr->s32_b4 = 0;
  target_ptr->s32_b8 = 0;
  target_ptr->s32_bc = 0;
  target_ptr->s32_c0 = 0;
  target_ptr->s32_c4 = 0;
  target_ptr->s32_c8 = 0;
  target_ptr->s32_cc = 0;
  target_ptr->s32_d0 = 0;
  FUN_00332018((LocalView_p2r9g_b11_00_002daba0_ptr6 *) (((u8 *) target_ptr) + 212), 0x80, 0x10);
  target_ptr->u16_ea = 0xffff;
  target_ptr->u8_e4 = 0;
  target_ptr->u8_e5 = 0;
  target_ptr->u8_e6 = 0xff;
  target_ptr->u8_e7 = 0xff;
  target_ptr->u8_e8 = 0;
  target_ptr->s32_ec = 0;
  target_ptr->s32_f0 = 0;
  if ((target_ptr->u8_8b & 1) != 1)
  {
    FUN_002e7808();
    target_ptr->u8_8a = target_ptr->u8_8a | 1;
    target_ptr->u8_8b = target_ptr->u8_8b | 1;
    FUN_002e782c();
  }
  if ((((u32) (gen_data_0053c928 != 0)) & ((~value2) >> 0x1f)) != 0)
  {
    if (GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002daba0_3, target_ptr->ptr_94) == 0)
    {
      target_ptr->u16_28 = 0x80;
      goto label_6;
    }
    if (GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002daba0_3, target_ptr->ptr_94)->s8_0 != '\0')
    {
      result = FUN_002d9800(value2, gt_u32_from_ptr(GT_LOAD_P(void, target_ptr->ptr_94)));
      target_ptr->u16_28 = result;
      goto label_6;
    }
  }
  target_ptr->u16_28 = 0x80;
  label_6:
  FUN_014b_002d9f88(target_ptr, 1);

  FUN_002e7808();
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_0);
  if (((void *) record_ptr) != target_ptr)
  {
    GT_STORE_P(record_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_4));
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_4);
    GT_STORE_P(target_ptr->ptr_4 , (void *) target_ptr);
    GT_STORE_P(item_ptr->ptr_0 , (void *) record_ptr);
    GT_STORE_P(target_ptr->ptr_0 , (void *) target_ptr);
  }
  object_ptr = GT_LOAD_P(void, gen_ptr_0053c678);
  GT_STORE_P(target_ptr->ptr_4 , (void *) gen_arru8_0053c678);
  GT_STORE_P(object_ptr->ptr_4 , (void *) target_ptr);
  GT_STORE_P(target_ptr->ptr_0 , (void *) object_ptr);
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002daba0_ptr6, target_ptr->ptr_4)->ptr_0 , (void *) target_ptr);
  FUN_002e782c();
  return target_ptr->s32_8;
}

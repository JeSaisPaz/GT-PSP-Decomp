/* GT PSP EBOOT 0x00089d84 - leaf helper */
#include "p2r9g_b02_00.h"
void p2r9g_p2r9g_b02_00_00089d84(Arg0Object_ee7f02 *value, void *value2, u16 *object3, void *value4)
{
  Frame_00089d84 frame;
  u16 word;
  LocalView_p2r9g_b02_00_00089d84_ptr *object_ptr;
  LocalView_p2r9g_b02_00_00089d84_ptr2 *item_ptr;
  LocalView_p2r9g_b02_00_00089d84_tmp *node_ptr;
  void *aux_ptr;
  s16 offset;
  void *temp_ptr;
  LocalView_p2r9g_b02_00_00089d84_tmp4 *record_ptr;
  u32 result;
  s8 state;
  u32 data_word;
  LocalView_p2r9g_b02_00_00089d84_ptr3 *owner_ptr;
  LocalView_p2r9g_b02_00_00089d84_ptr3 *target_ptr;
  LocalView_p2r9g_b02_00_00089d84_ptr3 *slot_ptr;
  u32 status;
  u32 mode;
  u16 *cursor;
  u32 flag;
  LocalView_p2r9g_b02_00_00089d84_tmp10 *entry_ptr;
  float value_f;
  u64 call_result;
  s32 delta;
  s32 kind;
  entry_ptr = 0;
  record_ptr = (void *) GT_LOAD_P(void, value->voidptr_4);
  GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, record_ptr->voidptr_618));
  if (((s32) (((u32) ((__UINTPTR_TYPE__) value4)))) < 1)
  {
    return;
  }
  word = *object3;
  GT_STORE_P(frame.slot_4c , (void *) object3);
  do
  {
    flag = (u32) word;
    object_ptr = (void *) FUN_000d6788(record_ptr, flag);
    frame.slot_228 = object_ptr->u32_0;
    frame.slot_224 = object_ptr->u32_4;
    frame.slot_218 = object_ptr->u32_10;
    frame.slot_220 = object_ptr->u32_8;
    frame.slot_214 = object_ptr->u32_14;
    frame.slot_210 = object_ptr->u32_18;
    frame.slot_20c = object_ptr->u32_1c;
    frame.slot_204 = object_ptr->u8_24;
    frame.slot_203 = object_ptr->u8_25;
    frame.slot_202 = object_ptr->u8_26;
    frame.slot_201 = object_ptr->u8_27;
    frame.slot_1fc = object_ptr->u32_2c;
    frame.slot_1f8 = object_ptr->u32_30;
    frame.slot_21c = object_ptr->u32_c;
    frame.slot_208 = object_ptr->u32_20;
    frame.slot_200 = object_ptr->u32_28;
    frame.slot_1f4 = object_ptr->u8_34;
    owner_ptr = ((void *) object_ptr) + 0x80;
    target_ptr = ((void *) object_ptr) + 0xc0;
    frame.slot_1c8 = object_ptr->u32_60;
    frame.slot_1c4 = object_ptr->u32_64;
    frame.slot_1c0 = object_ptr->u32_68;
    frame.slot_1bc = object_ptr->u32_6c;
    frame.slot_1f0 = object_ptr->u32_38;
    frame.slot_1ec = object_ptr->u8_3c;
    frame.slot_1e8 = object_ptr->u32_40;
    frame.slot_1e4 = object_ptr->u32_44;
    frame.slot_1e0 = object_ptr->u8_48;
    frame.slot_1dc = object_ptr->u32_4c;
    frame.slot_1d8 = object_ptr->u32_50;
    frame.slot_1d4 = object_ptr->u32_54;
    frame.slot_1d0 = object_ptr->u8_58;
    frame.slot_1cf = object_ptr->u8_59;
    frame.slot_1ce = object_ptr->u8_5a;
    frame.slot_1cd = object_ptr->u8_5b;
    frame.slot_1cc = object_ptr->u32_5c;
    frame.slot_1b8 = object_ptr->u32_70;
    frame.slot_1b4 = object_ptr->u32_74;
    frame.slot_1b0 = object_ptr->u32_78;
    frame.slot_1ac = object_ptr->u32_7c;
    slot_ptr = (void *) frame.slot_1a8;
    do
    {
      temp_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4);
      result = owner_ptr->u32_8;
      data_word = owner_ptr->u32_c;
      slot_ptr->u32_0 = owner_ptr->u32_0;
      owner_ptr = ((void *) owner_ptr) + 0x10;
      GT_STORE_P(slot_ptr->ptr_4 , (void *) temp_ptr);
      slot_ptr->u32_8 = result;
      slot_ptr->u32_c = data_word;
      slot_ptr = ((void *) slot_ptr) + 0x10;
    }
    while (owner_ptr != target_ptr);
    owner_ptr = ((void *) object_ptr) + 0x100;
    slot_ptr = (void *) frame.slot_168;
    do
    {
      temp_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_4);
      result = target_ptr->u32_8;
      data_word = target_ptr->u32_c;
      slot_ptr->u32_0 = target_ptr->u32_0;
      target_ptr = ((void *) target_ptr) + 0x10;
      GT_STORE_P(slot_ptr->ptr_4 , (void *) temp_ptr);
      slot_ptr->u32_8 = result;
      slot_ptr->u32_c = data_word;
      slot_ptr = (LocalView_p2r9g_b02_00_00089d84_ptr3 *) (((u8 *) slot_ptr) + 16);
    }
    while (target_ptr != owner_ptr);
    slot_ptr = (void *) frame.slot_128;
    do
    {
      temp_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4);
      result = owner_ptr->u32_8;
      data_word = owner_ptr->u32_c;
      slot_ptr->u32_0 = owner_ptr->u32_0;
      owner_ptr = (LocalView_p2r9g_b02_00_00089d84_ptr3 *) (((u8 *) owner_ptr) + 16);
      GT_STORE_P(slot_ptr->ptr_4 , (void *) temp_ptr);
      slot_ptr->u32_8 = result;
      slot_ptr->u32_c = data_word;
      slot_ptr = (LocalView_p2r9g_b02_00_00089d84_ptr3 *) (((u8 *) slot_ptr) + 16);
    }
    while (((void *) owner_ptr) != ((LocalView_p2r9g_b02_00_00089d84_ptr *) (((u8 *) object_ptr) + 320)));
    frame.slot_e8 = object_ptr->u32_140;
    target_ptr = (LocalView_p2r9g_b02_00_00089d84_ptr3 *) (((u8 *) object_ptr) + 324);
    slot_ptr = (void *) frame.slot_e4;
    do
    {
      temp_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_4);
      result = target_ptr->u32_8;
      data_word = target_ptr->u32_c;
      slot_ptr->u32_0 = target_ptr->u32_0;
      target_ptr = (LocalView_p2r9g_b02_00_00089d84_ptr3 *) (((u8 *) target_ptr) + 16);
      GT_STORE_P(slot_ptr->ptr_4 , (void *) temp_ptr);
      slot_ptr->u32_8 = result;
      slot_ptr->u32_c = data_word;
      slot_ptr = (LocalView_p2r9g_b02_00_00089d84_ptr3 *) (((u8 *) slot_ptr) + 16);
    }
    while (((void *) target_ptr) != ((LocalView_p2r9g_b02_00_00089d84_ptr *) (((u8 *) object_ptr) + 388)));
    frame.slot_a4 = object_ptr->u32_184;
    frame.slot_a0 = object_ptr->u32_188;
    frame.slot_9c = object_ptr->u32_18c;
    frame.slot_98 = object_ptr->u32_190;
    frame.slot_94 = object_ptr->u32_194;
    frame.slot_90 = object_ptr->u8_198;
    frame.slot_8f = object_ptr->u8_199;
    frame.slot_8c = object_ptr->u32_19c;
    frame.slot_88 = object_ptr->u32_1a0;
    frame.slot_84 = object_ptr->u32_1a4;
    frame.slot_80 = object_ptr->u32_1a8;
    frame.slot_7c = object_ptr->u32_1ac;
    frame.slot_78 = object_ptr->u32_1b0;
    frame.slot_74 = object_ptr->u32_1b4;
    frame.slot_70 = object_ptr->u32_1b8;
    frame.slot_6c = object_ptr->u32_1bc;
    frame.slot_68 = object_ptr->u32_1c0;
    frame.slot_64 = object_ptr->u32_1c4;
    frame.slot_60 = object_ptr->u32_1c8;
    delta = FUN_4f6f_000d90e4(value->u32_4, flag);
    temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_4);
    if (delta == 0)
    {
      delta = FUN_000d8858(temp_ptr, flag);
      if (delta == 0)
      {
        frame.slot_2dc = frame.slot_1b8;
        frame.slot_2d8 = frame.slot_214;
        frame.slot_2e0 = flag;
        frame.slot_1f0 = FUN_000ce774(GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50), &frame.slot_2e0);
        if (value->s32_1c == 1)
        {
          FUN_000ce808(GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50), value->u32_4, &frame.slot_2e0, frame.slot_1ac);
        }
        if (value->s32_34 != 0)
        {
          temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_4);
          if (frame.slot_214 < 2)
            goto label_1;
          item_ptr = (void *) FUN_000d8d28(temp_ptr, flag);
          value_f = (float) GT_LOAD_FN(Vcall_00089d84_1, GT_LOAD_P(Vtable_00089d84_ptr2, item_ptr->ptr_0)->ptr_1c)(item_ptr);
          delta = frame.slot_1f8;
          node_ptr = (LocalView_p2r9g_b02_00_00089d84_tmp *) (((u8 *) GT_LOAD_P(void, value->voidptr_34)) + (flag * 0xa8));
          aux_ptr = (LocalView_p2r9g_b02_00_00089d84_tmp *) (((u8 *) node_ptr) + 0xd78);
          node_ptr->u8_d8a = 1;
          node_ptr->u8_d89 = 1;
          node_ptr->u8_d8b = 0;
          node_ptr->s16_d8c = (s16) frame.slot_218;
          node_ptr->u32_d9c = 0;
          node_ptr->u32_d98 = frame.slot_1b0;
          temp_ptr = (void *) FUN_9d48_000cc9a8(&frame.slot_228, frame.slot_1f8);
          state = ((u8 *) ((__INTPTR_TYPE__) 0x1029))[(__UINTPTR_TYPE__) node_ptr];
          record_ptr = (LocalView_p2r9g_b02_00_00089d84_tmp4 *) (((u8 *) aux_ptr) + (delta * 4));
          GT_STORE_P(record_ptr->ptr_28 , (void *) temp_ptr);
          record_ptr->s32_68 = (s32) ((s16) gt_fpu_trunc_w(GenMulF(value_f, 3.6f)));
          if (state == '\0')
          {
            label_2:
            FUN_00086878((LocalView_p2r9g_b02_00_00089d84_tmp *) (((u8 *) node_ptr) + 0x1018), aux_ptr);

            record_ptr = (void *) GT_LOAD_P(void, value->voidptr_34);
          }
          else
          {
            record_ptr = (void *) GT_LOAD_P(void, value->voidptr_34);
            mode = node_ptr->u32_d9c;
            status = node_ptr->u32_103c;
            if ((node_ptr->u32_1038 != node_ptr->u32_d98) || (status != mode))
            {
              state = '\0';
              if ((mode < status) || ((mode == status) && (node_ptr->u32_d98 < node_ptr->u32_1038)))
              {
                state = '\x01';
              }
              if (record_ptr->s8_1c35 != state)
                goto label_2;
            }
          }
          FUN_00086f70(record_ptr, aux_ptr);
          FUN_f6ef_00086d94(value->u32_34, flag, aux_ptr);
          record_ptr = (void *) (GT_LOAD_P(void, value->voidptr_34) + (flag * 0x1b0));
          offset = (((s16) frame.slot_214) + record_ptr->s16_1562) + (-1);
          record_ptr->s16_1564 = offset;
          *((u32 *) (((0x1560 + (GenSrem(offset + (-1), 100) * 4)) + (void *) record_ptr) + 0x1c)) = node_ptr->u32_d98;
          temp_ptr = (void *) FUN_c601_000d67f0(value->u32_4, flag);
          FUN_5b02_000cc580(value_f, temp_ptr, frame.slot_1f8);
          delta = FUN_000cc9e8(&frame.slot_228);
          if (delta != 0)
          {
            FUN_000cc590(temp_ptr);
          }
          FUN_000cc674(temp_ptr);
        }
        temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_4);
      }
      else
      {
        temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_4);
      }
    }
    label_1:
    record_ptr = (void *) FUN_000d8eac(temp_ptr, flag);

    node_ptr = (void *) FUN_000d0fc0(value2);
    if (((void *) record_ptr) == node_ptr)
    {
      delta = FUN_543d_000d8858(value->u32_4, flag);
      if (delta == 0)
      {
        GenStoreLE(&frame.slot_2d4, 0, 4, (u64) 0);
        item_ptr = (void *) (&frame.slot_2d4);
        while (1)
        {
          item_ptr->s32_4 = 0;
          item_ptr = ((void *) item_ptr) + 8;
          if (((void *) item_ptr) == frame.slot_2c4)
            break;
          item_ptr->s32_0 = 0;
        }

        delta = FUN_000d22fc(value2);
        if (delta == 1)
        {
          delta = FUN_000d72c8(value->u32_4, flag);
          if (delta == 0)
          {
            state = GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50)->u32_0;
          }
          else
          {
            state = GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50)->u32_0;
            if (state == '\0')
            {
              GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50)->u32_0 = '\x01';
              return;
            }
          }
        }
        else
        {
          state = GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50)->u32_0;
        }
        if (state != '\0')
        {
          temp_ptr = (void *) ((__INTPTR_TYPE__) 0x481907ff);
          if (frame.slot_214 < 2)
          {
            label_3:
            record_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);

          }
          else
          {
            temp_ptr = (void *) FUN_000db160(value->u32_4, flag);
            delta = FUN_000d22fc(value2);
            if (delta == 0)
            {
              if (frame.slot_1f0 == 0)
              {
                result = value->u32_4;
              }
              else
              {
                frame.slot_2d4 = FUN_00088afc(value, flag, 1, 0);
                result = value->u32_4;
              }
              delta = FUN_3ea7_000d61c8(result, flag);
              if (delta == 1)
              {
                call_result = FUN_00088afc(value, flag, 1, 1);
                frame.slot_2cc = call_result;
                goto label_3;
              }
              record_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
            }
            else
            {
              delta = FUN_8752_000db324(value->u32_4, flag, 0);
              if (delta == 0x481907ff)
              {
                record_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
              }
              else
              {
                delta = FUN_2dd3_000db160(value->u32_4, flag);
                node_ptr = (void *) FUN_2dde_000db324(value->u32_4, flag, 0);
                GenStoreLE(&frame.slot_2d4, 0, 4, (u64) (delta - ((s32) ((__INTPTR_TYPE__) node_ptr))));
                if (((s32) frame.slot_2d4) != 0)
                  goto label_3;
                if (flag == GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50)->u32_22c)
                {
                  if ((-1) < GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50)->s32_300)
                  {
                    delta = FUN_2dd3_000db160(value->u32_4, flag);
                    frame.slot_2d4 = (((u64) ((u32) GenLoadLE(&frame.slot_2d4, 4, 4))) << 32) | ((u32) (delta - GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50)->s32_2fc));
                    goto label_3;
                  }
                  record_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
                }
                else
                {
                  record_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
                }
              }
            }
          }
          if (record_ptr != ((void *) ((__INTPTR_TYPE__) 2)))
          {
            node_ptr = (void *) FUN_7699_00113898(value->u32_8);
            record_ptr = 0;
            if (node_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
            {
              while (1)
              {
                node_ptr = (void *) record_ptr;
                delta = FUN_00113840(value->u32_8);
                if (((u32) delta) <= ((u32) ((__UINTPTR_TYPE__) node_ptr)))
                  break;
                delta = FUN_8d1b_00114438(GT_LOAD_P(void, value->voidptr_8), flag, node_ptr);
                if (delta != 0)
                {
                  FUN_02f4_0008724c(value, node_ptr, temp_ptr, &frame.slot_2d4);
                }
                kind = FUN_3f1d_00114438(GT_LOAD_P(void, value->voidptr_8), GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00089d84_1, frame.slot_50)->u32_20c, node_ptr);
                record_ptr = (void *) (((u8 *) node_ptr) + 1);
                if (kind != 0)
                {
                  FUN_1fde_0008724c(value, node_ptr, 0, &frame.slot_2cc);
                }
              }

            }
          }
        }
      }
    }
    entry_ptr = (void *) (((u8 *) entry_ptr) + 1);
    object3 = object3 + 1;
    if (value4 == entry_ptr)
    {
      record_ptr = 0;
      word = *GT_LOAD_P(u16, frame.slot_4c);
      cursor = (void *) GT_LOAD_P(u16, frame.slot_4c);
      while (1)
      {
        flag = (u32) word;
        frame.slot_2c4[1] = 0xc;
        record_ptr = (void *) (((u8 *) record_ptr) + 1);
        frame.slot_2b8 = flag;
        entry_ptr = (void *) FUN_c601_000d6788(value->u32_4, flag);
        frame.slot_2b4 = entry_ptr->u32_74;
        cursor = cursor + 1;
        entry_ptr = (void *) FUN_c601_000d6788(value->u32_4, flag);
        frame.slot_2b0 = entry_ptr->u32_14;
        entry_ptr = (void *) FUN_c601_000d6788(value->u32_4, flag);
        frame.slot_2ac = entry_ptr->s8_199 != '\0';
        FUN_0008f6a4(GT_LOAD_P(void, value->voidptr_18), frame.slot_2c4 + 1);
        if (value4 == record_ptr)
          break;
        word = *cursor;
      }

      return;
    }
    record_ptr = (void *) GT_LOAD_P(void, value->voidptr_4);
    word = *object3;
  }
  while (1);
}

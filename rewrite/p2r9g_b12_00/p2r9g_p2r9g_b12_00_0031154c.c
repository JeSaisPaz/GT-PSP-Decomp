/* GT PSP EBOOT 0x0031154c - leaf helper */
#include "p2r9g_b12_00.h"
void *p2r9g_p2r9g_b12_00_0031154c(u32 value, u32 *object2, void *value3)
{
  Frame_0031154c frame;
  u32 *aux_ptr;
  void *cursor;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  u32 payload;
  u32 raw_value;
  u32 cell;
  u32 slot_value;
  u32 entry_value;
  u32 quantity;
  u32 number;
  u32 number_1;
  u32 number_2;
  u32 number_3;
  u32 number_4;
  u32 number_5;
  u32 number_6;
  LocalView_p2r9g_b12_00_0031154c_ptr3 *object_ptr;
  u32 offset;
  LocalView_p2r9g_b12_00_0031154c_ptr3 *item_ptr;
  u32 number_7;
  frame.slot_38 = value;
  GT_STORE_P(frame.slot_34 , (void *) value3);
  FUN_003304e0(gen_arru8_00543840);
  frame.slot_70 = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_34));
  object_ptr = (void *) object2;
  if ((((u32) ((__UINTPTR_TYPE__) object2)) & 0xf) != 0)
  {
    GT_STORE_P(frame.slot_7c , (LocalView_p2r9g_b12_00_0031154c_ptr3 *) ((__INTPTR_TYPE__) (0x10 - (((u32) ((__UINTPTR_TYPE__) object2)) & 0xf))));
    if (GT_LOAD_P(void, frame.slot_34) < ((void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031154c_ptr3, frame.slot_7c)))
    {
      GT_STORE_P(frame.slot_7c , (void *) GT_LOAD_P(void, frame.slot_34));
    }
    frame.slot_70 = ((u8 *) GT_LOAD_P(void, frame.slot_34)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031154c_ptr3, frame.slot_7c));
    object_ptr = (void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_7c) + (u32) (__UINTPTR_TYPE__) object2);
    GT_STORE_P(frame.slot_80 , (void *) object2);
    cursor = (void *) FUN_dcd8_00308650(frame.slot_38, &frame.slot_80);
    if (((s32) ((__INTPTR_TYPE__) cursor)) < 0)
      goto label_1;
  }
  if (0xf < frame.slot_70)
  {
    do
    {
      offset = frame.slot_70 & 0xfffffff0;
      if (offset == 0)
        goto label_2;
      if (0x7fff < offset)
      {
        offset = 0x8000;
      }
      frame.slot_70 = frame.slot_70 - offset;
      GT_STORE_P(frame.slot_88 , (void *) gen_arru8_00543880);
      frame.slot_84 = offset;
      cursor = (void *) FUN_dcd8_00308650(frame.slot_38, &frame.slot_88);
      if (((s32) ((__INTPTR_TYPE__) cursor)) < 0)
        goto label_1;
      frame.slot_40 = offset >> 7;
      frame.slot_3c = offset >> 4;
      item_ptr = (void *) gen_arru32_00543880;
      if (frame.slot_40 != 0)
      {
        frame.slot_6c = 0;
        do
        {
          frame.slot_50 = item_ptr->u32_60;
          word = item_ptr->u32_10;
          bits = item_ptr->u32_20;
          raw_value = item_ptr->u32_30;
          quantity = item_ptr->u32_40;
          number_3 = item_ptr->u32_50;
          frame.slot_60 = item_ptr->u32_70;
          frame.slot_4c = item_ptr->u32_64;
          data_word = item_ptr->u32_14;
          code_word = item_ptr->u32_24;
          cell = item_ptr->u32_34;
          number = item_ptr->u32_44;
          number_4 = item_ptr->u32_54;
          frame.slot_5c = item_ptr->u32_74;
          frame.slot_48 = item_ptr->u32_68;
          field_value = item_ptr->u32_18;
          token = item_ptr->u32_28;
          slot_value = item_ptr->u32_38;
          number_1 = item_ptr->u32_48;
          number_5 = item_ptr->u32_58;
          frame.slot_58 = item_ptr->u32_78;
          frame.slot_44 = item_ptr->u32_6c;
          raw_word = item_ptr->u32_1c;
          payload = item_ptr->u32_2c;
          entry_value = item_ptr->u32_3c;
          number_2 = item_ptr->u32_4c;
          number_6 = item_ptr->u32_5c;
          frame.slot_54 = item_ptr->u32_7c;
          object_ptr->u32_0 = item_ptr->u32_0;
          frame.slot_6c = frame.slot_6c + 1;
          object_ptr->u32_4 = item_ptr->u32_4;
          object_ptr->u32_8 = item_ptr->u32_8;
          number_7 = item_ptr->u32_c;
          object_ptr->u32_1c = raw_word;
          item_ptr = ((void *) item_ptr) + 0x80;
          object_ptr->u32_c = number_7;
          object_ptr->u32_2c = payload;
          object_ptr->u32_3c = entry_value;
          object_ptr->u32_4c = number_2;
          object_ptr->u32_5c = number_6;
          object_ptr->u32_6c = frame.slot_44;
          object_ptr->u32_10 = word;
          object_ptr->u32_7c = frame.slot_54;
          object_ptr->u32_14 = data_word;
          object_ptr->u32_18 = field_value;
          object_ptr->u32_20 = bits;
          object_ptr->u32_24 = code_word;
          object_ptr->u32_28 = token;
          object_ptr->u32_30 = raw_value;
          object_ptr->u32_34 = cell;
          object_ptr->u32_38 = slot_value;
          object_ptr->u32_40 = quantity;
          object_ptr->u32_44 = number;
          object_ptr->u32_48 = number_1;
          object_ptr->u32_50 = number_3;
          object_ptr->u32_54 = number_4;
          object_ptr->u32_58 = number_5;
          object_ptr->u32_60 = frame.slot_50;
          object_ptr->u32_64 = frame.slot_4c;
          object_ptr->u32_68 = frame.slot_48;
          object_ptr->u32_70 = frame.slot_60;
          object_ptr->u32_74 = frame.slot_5c;
          object_ptr->u32_78 = frame.slot_58;
          object_ptr = ((void *) object_ptr) + 0x80;
        }
        while (frame.slot_40 != frame.slot_6c);
      }
      if ((frame.slot_3c & 7) != 0)
      {
        cursor = 0;
        do
        {
          cursor = cursor + 1;
          object_ptr->u32_0 = item_ptr->u32_0;
          object_ptr->u32_4 = item_ptr->u32_4;
          object_ptr->u32_8 = item_ptr->u32_8;
          aux_ptr = &item_ptr->u32_c;
          item_ptr = (void *) (&item_ptr->u32_10);
          object_ptr->u32_c = *aux_ptr;
          object_ptr = (void *) (&object_ptr->u32_10);
        }
        while ((frame.slot_3c & 7) != ((u32) ((__UINTPTR_TYPE__) cursor)));
      }
    }
    while (0xf < frame.slot_70);
  }
  cursor = (void *) GT_LOAD_P(void, frame.slot_34);
  if (frame.slot_70 != 0)
  {
    label_2:
    frame.slot_8c = frame.slot_70;

    GT_STORE_P(frame.slot_90 , (void *) object_ptr);
    cursor = (void *) FUN_dcd8_00308650(frame.slot_38, &frame.slot_90);
    if ((-1) < ((s32) ((__INTPTR_TYPE__) cursor)))
    {
      cursor = (void *) GT_LOAD_P(void, frame.slot_34);
    }
  }
  label_1:
  FUN_73c9_0033057c(gen_arru8_00543840);

  return cursor;
}

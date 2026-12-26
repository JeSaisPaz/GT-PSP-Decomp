/* GT PSP EBOOT 0x0005c080 - leaf helper */
#include "p2r9g_b01_00.h"
void p2r9g_p2r9g_b01_00_0005c080(Arg0Object_320c4b *value, u32 value2)
{
  Frame_0005c080 frame;
  s16 state;
  u16 word;
  s16 data_word;
  u32 status;
  s32 offset;
  LocalView_p2r9g_b01_00_0005c080_tmp3 *object_ptr;
  s32 delta;
  LocalView_p2r9g_b01_00_0005c080_tmp5 *item_ptr;
  LocalView_p2r9g_b01_00_0005c080_tmp6 *node_ptr;
  LocalView_p2r9g_b01_00_0005c080_tmp7 *record_ptr;
  u32 result;
  s16 *cursor;
  s8 mode;
  void *scan_ptr;
  LocalView_p2r9g_b01_00_0005c080_tmp10 *owner_ptr;
  void *walk_ptr;
  u32 flag;
  s32 call_result;
  u16 *offset_ptr;
  LocalView_p2r9g_b01_00_0005c080_tmp7 *target_ptr;
  frame.slot_4c = (value2 & 3) >> 1;
  flag = (value2 ^ 1) & 1;
  if (flag == 0)
  {
    status = value->u32_3e78 ^ 1;
  }
  else
  {
    status = value->u32_3e78;
  }
  node_ptr = ((void *) value) + (status * 0x1c38);
  walk_ptr = ((void *) node_ptr) + 0x608;
  offset = FUN_000d5f80(value->u32_5ac);
  state = node_ptr->s16_223a;
  cursor = ((void *) node_ptr) + 0x2232;
  record_ptr = 0;
  object_ptr = (void *) value;
  do
  {
    record_ptr = ((void *) record_ptr) + 1;
    object_ptr->u16_3e7c = 0xffff;
    object_ptr = ((void *) object_ptr) + 2;
  }
  while (record_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
  if (node_ptr->s8_223c == '\0')
  {
    object_ptr = 0;
    if (0 < offset)
    {
      node_ptr = 0;
      offset_ptr = &value->u16_3e7c;
      result = value->u32_5ac;
      while (1)
      {
        record_ptr = (void *) FUN_000d890c(result, node_ptr);
        if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          *offset_ptr = (s16) ((__INTPTR_TYPE__) node_ptr);
          object_ptr = (LocalView_p2r9g_b01_00_0005c080_tmp3 *) (((u8 *) object_ptr) + 1);
          offset_ptr = (u16 *) (((u8 *) offset_ptr) + 2);
        }
        node_ptr = (LocalView_p2r9g_b01_00_0005c080_tmp6 *) (((u8 *) node_ptr) + 1);
        if (((u32) offset) == ((u32) ((__UINTPTR_TYPE__) node_ptr)))
          break;
        result = value->u32_5ac;
      }

    }
  }
  else
  {
    object_ptr = (LocalView_p2r9g_b01_00_0005c080_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((offset * 2) + 0x1eU) & 0xfffffff0) - (u8 *) &frame.slot_50)));
    GT_STORE_P(frame.slot_48 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) (&frame.slot_50)))));
    offset_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) (&frame.slot_50))));
    if (0 < offset)
    {
      record_ptr = 0;
      GT_STORE_P(frame.slot_48 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) (&frame.slot_50)))));
      do
      {
        record_ptr = (LocalView_p2r9g_b01_00_0005c080_tmp7 *) (((u8 *) record_ptr) + 1);
        *offset_ptr = 0;
        offset_ptr = (u16 *) (((u8 *) offset_ptr) + 2);
      }
      while (((u32) offset) != ((u32) ((__UINTPTR_TYPE__) record_ptr)));
    }
    object_ptr = 0;
    if (flag == 0)
    {
      node_ptr = 0;
      if (0 < state)
      {
        data_word = *cursor;
        while (1)
        {
          node_ptr = (LocalView_p2r9g_b01_00_0005c080_tmp6 *) (((u8 *) node_ptr) + 1);
          record_ptr = (void *) FUN_c601_000d890c(value->u32_5ac, (s32) data_word);
          walk_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object_ptr)) * 2));
          if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_P(s16, frame.slot_48)[data_word] = (s16) ((__UINTPTR_TYPE__) ((void *) ((s16 *) ((__INTPTR_TYPE__) 1))));
            object_ptr = (LocalView_p2r9g_b01_00_0005c080_tmp3 *) (((u8 *) object_ptr) + 1);
            *((s16 *) (((u8 *) (((u32) ((__UINTPTR_TYPE__) value)) + walk_ptr)) + 0x3e7c)) = data_word;
          }
          cursor = cursor + 1;
          if (state == ((u32) ((__UINTPTR_TYPE__) node_ptr)))
            break;
          data_word = *cursor;
        }

      }
    }
    else
    {
      GT_STORE_P(frame.slot_50 , (void *) ((__INTPTR_TYPE__) ((s32) node_ptr->s16_2230)));
      cursor = (void *) (((void *) node_ptr) + 0x2228);
      object_ptr = 0;
      record_ptr = (LocalView_p2r9g_b01_00_0005c080_tmp7 *) ((__INTPTR_TYPE__) (-1));
      if (GT_LOAD_P(void, frame.slot_50) != 0)
      {
        target_ptr = 0;
        record_ptr = (void *) value;
        do
        {
          state = *cursor;
          call_result = (s32) state;
          target_ptr = ((void *) target_ptr) + 1;
          delta = FUN_543d_000d890c(value->u32_5ac, call_result);
          cursor = cursor + 1;
          if ((delta == 1) && (((u8 *) ((__INTPTR_TYPE__) 0x102a))[(__UINTPTR_TYPE__) ((call_result * 0xa8) + walk_ptr)] != '\0'))
          {
            GT_LOAD_P(s16, frame.slot_48)[call_result] = (s16) ((__UINTPTR_TYPE__) ((void *) ((s16 *) ((__INTPTR_TYPE__) 1))));
            object_ptr = ((void *) object_ptr) + 1;
            record_ptr->s16_3e7c = state;
          }
          record_ptr = ((void *) record_ptr) + 2;
        }
        while (GT_LOAD_P(void, frame.slot_50) != target_ptr);
        record_ptr = (void *) (((u8 *) object_ptr) + (-1));
      }
      delta = 0;
      target_ptr = (void *) value;
      while (((u32) delta) < ((u32) ((__UINTPTR_TYPE__) record_ptr)))
      {
        call_result = (s32) target_ptr->s16_3e7c;
        delta = delta + 1;
        owner_ptr = ((call_result * 0xa8) + walk_ptr) + 0x1018;
        if (((u32) delta) < ((u32) ((__UINTPTR_TYPE__) object_ptr)))
        {
          cursor = (void *) (((void *) ((delta * 2) + value)) + 0x3e7c);
          scan_ptr = 0;
          do
          {
            state = *cursor;
            status = owner_ptr->u32_24;
            item_ptr = (state * 0xa8) + walk_ptr;
            flag = item_ptr->u32_103c;
            scan_ptr = scan_ptr + 1;
            mode = '\0';
            if (owner_ptr->u32_20 == item_ptr->u32_1038)
            {
              if (status != flag)
                goto label_1;
            }
            else
            {
              label_1:
              if (flag < status)
              {
                mode = '\x01';
              }
              else
                if ((flag == status) && (item_ptr->u32_1038 < owner_ptr->u32_20))
              {
                mode = '\x01';
              }

              if (node_ptr->s8_223d != mode)
              {
                *cursor = (s16) call_result;
                target_ptr->s16_3e7c = state;
                call_result = (s32) state;
                owner_ptr = (void *) (((void *) item_ptr) + 0x1018);
              }
            }
            cursor = cursor + 1;
          }
          while (((u32) ((__UINTPTR_TYPE__) scan_ptr)) != (((s32) ((__INTPTR_TYPE__) object_ptr)) - delta));
        }
        target_ptr = ((void *) target_ptr) + 2;
      }

    }
    if (0 < offset)
    {
      offset_ptr = (void *) (((void *) ((((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) + value)) + 0x3e7c);
      node_ptr = 0;
      cursor = (void *) GT_LOAD_P(s16, frame.slot_48);
      do
      {
        record_ptr = (void *) FUN_dcd8_000d890c(value->u32_5ac, node_ptr);
        if ((record_ptr == ((void *) ((__INTPTR_TYPE__) 1))) && ((*cursor) == 0))
        {
          *offset_ptr = (s16) ((__INTPTR_TYPE__) node_ptr);
          object_ptr = ((void *) object_ptr) + 1;
          offset_ptr = offset_ptr + 1;
        }
        node_ptr = ((void *) node_ptr) + 1;
        cursor = cursor + 1;
      }
      while (((u32) offset) != ((u32) ((__UINTPTR_TYPE__) node_ptr)));
    }
  }
  if ((frame.slot_4c != 0) && (0 < (((s32) ((__INTPTR_TYPE__) object_ptr)) / 2)))
  {
    offset_ptr = (void *) (((void *) ((((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) + value)) + 0x3e7a);
    offset = 0;
    do
    {
      word = *offset_ptr;
      offset = offset + 1;
      *offset_ptr = value->u16_3e7c;
      offset_ptr = offset_ptr + (-1);
      value->u16_3e7c = word;
      value = ((Arg0Object_320c4b *) ((void *) value + 0x2));
    }
    while (offset != (((s32) ((__INTPTR_TYPE__) object_ptr)) / 2));
  }
  return;
}

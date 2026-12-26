/* GT PSP EBOOT 0x0005d6a8 - leaf helper */
#include "p2r9g_b01_00.h"
void p2r9g_p2r9g_b01_00_0005d6a8(Arg0Object_767c49 *value)
{
  s8 state;
  s16 word;
  s16 offset;
  u16 result;
  LocalView_p2r9g_b01_00_0005d6a8_tmp *object_ptr;
  u32 status;
  LocalView_p2r9g_b01_00_0005d6a8_tmp3 *item_ptr;
  LocalView_p2r9g_b01_00_0005d6a8_tmp4 *node_ptr;
  s8 mode;
  u32 flag;
  s16 *cursor;
  void *scan_ptr;
  s32 data_word;
  LocalView_p2r9g_b01_00_0005d6a8_tmp8 *record_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  void *work_ptr;
  work_ptr = (void *) FUN_000d6a84(value->u32_5ac);
  if (work_ptr != 0)
  {
    node_ptr = ((void *) value) + (value->s32_3e78 * 0x1c38);
    aux_ptr = ((void *) node_ptr) + 0x608;
    work_ptr = (void *) FUN_000d5c50(value->u32_5ac, 0, aux_ptr);
    if (work_ptr != 0)
    {
      FUN_0005d538(value, aux_ptr, work_ptr);
    }
    if (node_ptr->s8_223c != '\0')
    {
      offset = FUN_000d6160(value->u32_5ac);
      node_ptr->s16_223a = offset;
      if (0 < offset)
      {
        object_ptr = aux_ptr;
        temp_ptr = 0;
        do
        {
          call_ptr = ((u8 *) temp_ptr) + 1;
          result = FUN_000d6170(value->u32_5ac, temp_ptr);
          offset = node_ptr->s16_223a;
          object_ptr->u16_1c2a = result;
          object_ptr = ((void *) object_ptr) + 2;
          temp_ptr = call_ptr;
        }
        while (((u32) ((__UINTPTR_TYPE__) call_ptr)) < offset);
      }
      node_ptr->u16_2230 = 0;
      work_ptr = (void *) FUN_7699_000d5f80(value->u32_5ac);
      if (((s32) (((u32) ((__UINTPTR_TYPE__) work_ptr)))) < 1)
      {
        offset = node_ptr->s16_2230;
      }
      else
      {
        call_ptr = 0;
        temp_ptr = aux_ptr;
        do
        {
          status = FUN_0ed3_000d890c(value->u32_5ac, call_ptr);
          if ((status < 2) && (((u8 *) ((__INTPTR_TYPE__) 0x102a))[(__UINTPTR_TYPE__) temp_ptr] != '\0'))
          {
            offset = node_ptr->s16_2230;
            *((s16 *) ((((u8 *) aux_ptr) + (offset * 2)) + 0x1c20)) = (s16) ((__INTPTR_TYPE__) call_ptr);
            node_ptr->s16_2230 = offset + 1;
          }
          call_ptr = ((u8 *) call_ptr) + 1;
          temp_ptr = ((u8 *) temp_ptr) + 0xa8;
        }
        while (work_ptr != call_ptr);
        offset = node_ptr->s16_2230;
      }
      temp_ptr = 0;
      object_ptr = aux_ptr;
      while (call_ptr = (void *) ((__INTPTR_TYPE__) ((s32) offset)), ((s32) ((__INTPTR_TYPE__) temp_ptr)) < ((s32) offset) - 1)
      {
        data_word = (s32) object_ptr->s16_1c20;
        temp_ptr = ((u8 *) temp_ptr) + 1;
        record_ptr = (LocalView_p2r9g_b01_00_0005d6a8_tmp8 *) ((((u8 *) aux_ptr) + (data_word * 0xa8)) + 0x1018);
        if (((s32) (__INTPTR_TYPE__) (temp_ptr)) < ((s32) (__INTPTR_TYPE__) (call_ptr)))
        {
          state = node_ptr->s8_223d;
          cursor = (void *) ((((u8 *) aux_ptr) + (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 2)) + 0x1c20);
          scan_ptr = temp_ptr;
          do
          {
            word = *cursor;
            flag = record_ptr->u32_24;
            item_ptr = (LocalView_p2r9g_b01_00_0005d6a8_tmp3 *) (((u8 *) aux_ptr) + (word * 0xa8));
            status = item_ptr->u32_103c;
            scan_ptr = scan_ptr + 1;
            mode = '\0';
            if ((record_ptr->u32_20 != item_ptr->u32_1038) || (flag != status))
            {
              if (status < flag)
              {
                mode = '\x01';
              }
              else
                if ((status == flag) && (item_ptr->u32_1038 < record_ptr->u32_20))
              {
                mode = '\x01';
              }
              if (state != mode)
              {
                *cursor = (s16) data_word;
                object_ptr->s16_1c20 = word;
                data_word = (s32) word;
                record_ptr = ((void *) item_ptr) + 0x1018;
              }
            }
            cursor = cursor + 1;
          }
          while (((s32) (__INTPTR_TYPE__) (scan_ptr)) < ((s32) (__INTPTR_TYPE__) (call_ptr)));
        }
        object_ptr = ((void *) object_ptr) + 2;
      }

    }
  }
  return;
}

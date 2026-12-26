/* GT PSP EBOOT 0x003a70a0 - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_fill_insert_003a70a0(Arg0Object_9d7542 *object, void *value2, void *value3, Arg3Object_635591 *object4)
{
  Frame_003a70a0 frame;
  u32 *aux_ptr;
  u32 word;
  void *cursor;
  void *temp_ptr;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 *call_ptr;
  LocalView_p2r9g_b14_00_003a70a0_ptr6 *object_ptr;
  void *scan_ptr;
  void *walk_ptr;
  LocalView_p2r9g_b14_00_003a70a0_ptr4 *item_ptr;
  LocalView_p2r9g_b14_00_003a70a0_ptr6 *node_ptr;
  LocalView_p2r9g_b14_00_003a70a0_ptr6 *record_ptr;
  u32 *data_ptr;
  u32 *work_ptr;
  s32 offset;
  u32 *offset_ptr;
  s32 delta;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_40)[0], (void *) value3);
  if (value3 == 0)
  {
    return;
  }
  work_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (((u32) ((__UINTPTR_TYPE__) value3)) <= ((u32) (((s32) ((u32) ((((u8 *) GT_LOAD_P(void, object->voidptr_8)) - ((u8 *) work_ptr)) >> 2) * 0x2fa0be83u)))))
  {
    item_ptr = (void *) object4;
    record_ptr = (void *) frame.slot_f4;
    do
    {
      word = item_ptr->u32_4;
      value = item_ptr->u32_8;
      data_word = item_ptr->u32_c;
      record_ptr->u32_0 = item_ptr->u32_0;
      item_ptr = ((void *) item_ptr) + 0x10;
      data_ptr = ((void *) record_ptr) + 0x10;
      record_ptr->u32_4 = word;
      record_ptr->u32_8 = value;
      record_ptr->u32_c = data_word;
      record_ptr = (void *) data_ptr;
    }
    while (item_ptr != (((void *) object4) + 0xa0));
    cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) work_ptr) - value2_bytes) >> 2));
    word = object4->u32_a8;
    *data_ptr = item_ptr->u32_0;
    GT_STORE_P(frame.slot_50 , (void *) gen_tbl_004bf528);
    frame.slot_4c = word;
    if (((u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 0x2fa0be83)) <= ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      FUN_003a6ca0(work_ptr, value3 + (((s32) ((__INTPTR_TYPE__) cursor)) * (-0x2fa0be83)), frame.slot_f4, &frame.slot_fb);
      walk_ptr = GT_LOAD_P(void, object->voidptr_4) + ((s32) ((((u32 *) frame.slot_40)[0] + (((s32) ((__INTPTR_TYPE__) cursor)) * (-0x2fa0be83))) * 0xac));
      GT_STORE_P(object->ptr_4 , (void *) walk_ptr);
      FUN_003a6bc8(value2, work_ptr, walk_ptr, &frame.slot_fc);
      GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 4)));
      FUN_003a670c(value2, work_ptr, frame.slot_f4);
      return;
    }
    FUN_003a6ae0((u32 *) (((u8 *) work_ptr) + ((((s32) ((__INTPTR_TYPE__) value3)) * (-0x2b)) * 4)), work_ptr, work_ptr, frame.slot_fa);
    cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) (((s32) ((__INTPTR_TYPE__) ((void *) (((u8 *) work_ptr) + (((u8 *) ((__INTPTR_TYPE__) (((u32 *) frame.slot_40)[0] * (-0xac)))) - value2_bytes))))) >> 2) * 0x2fa0be83u))));
    GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_40)[0] * 0xac)));
    if (cursor != 0)
    {
      data_ptr = (u32 *) ((((u8 *) work_ptr) + ((s32) ((((u32 *) frame.slot_40)[0] * (-0x2b)) * 4))) + (-172));
      walk_ptr = 0;
      item_ptr = (void *) data_ptr;
      record_ptr = (void *) work_ptr;
      while (1)
      {
        work_ptr = (u32 *) (((u8 *) work_ptr) + (-172));
        object_ptr = (void *) work_ptr;
        node_ptr = (void *) data_ptr;
        if (((((u32) ((__UINTPTR_TYPE__) data_ptr)) | ((u32) ((__UINTPTR_TYPE__) work_ptr))) & 3) == 0)
        {
          do
          {
            word = node_ptr->u32_4;
            value = node_ptr->u32_8;
            data_word = node_ptr->u32_c;
            object_ptr->u32_0 = node_ptr->u32_0;
            node_ptr = ((void *) node_ptr) + 0x10;
            call_ptr = ((void *) object_ptr) + 0x10;
            object_ptr->u32_4 = word;
            object_ptr->u32_8 = value;
            object_ptr->u32_c = data_word;
            object_ptr = (void *) call_ptr;
          }
          while (((void *) node_ptr) != ((u32 *) (((u8 *) data_ptr) + 160)));
          *call_ptr = node_ptr->u32_0;
        }
        else
        {
          do
          {
            word = node_ptr->u32_0;
            value = node_ptr->u32_4;
            data_word = node_ptr->u32_8;
            field_value = node_ptr->u32_c;
            node_ptr = ((void *) node_ptr) + 0x10;
            object_ptr->u32_0 = word;
            object_ptr->u32_4 = value;
            call_ptr = (void *) (((u8 *) object_ptr) + 16);
            object_ptr->u32_8 = data_word;
            object_ptr->u32_c = field_value;
            object_ptr = (void *) call_ptr;
          }
          while (((void *) node_ptr) != ((u32 *) (((u8 *) data_ptr) + 160)));
          *call_ptr = node_ptr->u32_0;
        }
        walk_ptr = walk_ptr + 1;
        data_ptr = (u32 *) (((u8 *) data_ptr) + (-172));
        ((u32 *) record_ptr)[-1] = item_ptr->u32_a8;
        if (walk_ptr == cursor)
          break;
        item_ptr = (LocalView_p2r9g_b14_00_003a70a0_ptr4 *) (((u8 *) item_ptr) + (-172));
        record_ptr = (void *) (((u8 *) record_ptr) + (-172));
      }

    }
    FUN_003a670c(value2, value2 + (((u32 *) frame.slot_40)[0] * 0xac), frame.slot_f4);
    return;
  }
  delta = object->s32_0;
  cursor = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) work_ptr)) - delta) >> 2));
  scan_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) cursor)) * 0x2fa0be83));
  frame.slot_f8 = (u32) ((__UINTPTR_TYPE__) scan_ptr);
  if (((((s32) ((__INTPTR_TYPE__) cursor)) * (-0x2fa0be83)) + 0x17d05f4U) < ((u32) ((__UINTPTR_TYPE__) value3)))
  {
    FUN_1eba_00356ddc(gen_str_0049c758);
  }
  aux_ptr = (void *) frame.slot_40;
  if (value3 <= scan_ptr)
  {
    aux_ptr = &frame.slot_f8;
  }
  temp_ptr = scan_ptr + (*aux_ptr);
  cursor = (void *) ((__INTPTR_TYPE__) (-0x10));
  if (scan_ptr <= temp_ptr)
  {
    offset = 0;
    cursor = 0;
    if (temp_ptr == 0)
      goto label_1;
    cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 0xac));
  }
  offset = FUN_73c9_00331da0(cursor);
  delta = object->s32_0;
  label_1:
  offset_ptr = (void *) FUN_003a6fc8(delta, value2, offset, &frame.slot_fd);

  FUN_fix61c1ca_003a6ef0(offset_ptr, ((u32 *) frame.slot_40)[0], object4, &frame.slot_fe);
  offset_ptr = (void *) FUN_9ca3_003a6fc8(value2, GT_LOAD_P(void, object->voidptr_4), (void *) (((u8 *) offset_ptr) + (((u32 *) frame.slot_40)[0] * 0xac)), &frame.slot_ff);
  FUN_003a64e0(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_100);
  if (object->s32_0 != 0)
  {
    FUN_af41_00331254(*((u32 *) (((u8 *) object) + 0x0)));
  }
  GT_STORE_P(object->ptr_8 , (void *) (offset + cursor));
  GT_STORE_P(object->ptr_4 , (void *) offset_ptr);
  object->s32_0 = offset;
  return;
}

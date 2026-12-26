/* GT PSP EBOOT 0x003db434 - leaf helper */
#include "p2r9g_b15_00.h"
void fn_str_vector_m_fill_insert_003db434(Arg0Object_5517f7 *object, void *value2, void *value3, Arg3Object_250125 *object4)
{
  Frame_003db434 frame;
  u32 *aux_ptr;
  void *cursor;
  void *temp_ptr;
  void *scan_ptr;
  void *walk_ptr;
  u32 *offset_ptr;
  u32 *call_ptr;
  void *data_ptr;
  u32 *position_ptr;
  s32 offset;
  u32 *work_ptr;
  u32 *range_ptr;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 == 0)
  {
    return;
  }
  if (((u32) ((__UINTPTR_TYPE__) value3)) <= ((u32) (((s32) ((u32) ((((u8 *) GT_LOAD_P(void, object->voidptr_8)) - ((u8 *) GT_LOAD_P(void, object->voidptr_4))) >> 2) * 0xb6db6db7u)))))
  {
    offset = object4->u32_8;
    frame.slot_50 = object4->u32_0;
    frame.slot_4c = 0;
    cursor = (void *) ((__INTPTR_TYPE__) ((offset - object4->u32_4) >> 1));
    data_ptr = 0;
    walk_ptr = 0;
    GT_STORE_P(frame.slot_48 , 0);
    frame.slot_44 = 0;
    if (cursor != 0)
    {
      data_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) << 1));
      walk_ptr = (void *) FUN_00331da0(data_ptr);
      offset = object4->u32_8;
    }
    frame.slot_44 = ((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) data_ptr));
    data_ptr = 0;
    frame.slot_4c = (s32) ((__INTPTR_TYPE__) walk_ptr);
    GT_STORE_P(frame.slot_48 , (void *) walk_ptr);
    GT_STORE_P(frame.slot_48 , (void *) FUN_ea2f_fix8e1d41_003d98d8(GT_LOAD_P(void, object4->voidptr_4), offset, walk_ptr, &frame.slot_5d));
    cursor = 0;
    offset = object4->u32_14;
    frame.slot_40 = 0;
    walk_ptr = (void *) ((__INTPTR_TYPE__) ((offset - object4->u32_10) >> 1));
    GT_STORE_P(frame.slot_3c , 0);
    frame.slot_38 = 0;
    if (walk_ptr != 0)
    {
      data_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) << 1));
      cursor = (void *) FUN_00331da0(data_ptr);
      offset = object4->u32_14;
    }
    frame.slot_38 = ((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) data_ptr));
    frame.slot_40 = (s32) ((__INTPTR_TYPE__) cursor);
    GT_STORE_P(frame.slot_3c , (void *) cursor);
    GT_STORE_P(frame.slot_3c , (void *) FUN_ea2f_fix8e1d41_003d9910(GT_LOAD_P(void, object4->voidptr_10), offset, cursor, &frame.slot_5e));
    work_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) work_ptr) - value2_bytes) >> 2));
    if (((u32) ((u32 *) frame.slot_30)[0]) < ((u32) (((s32) ((__INTPTR_TYPE__) cursor)) * (-0x49249249))))
    {
      FUN_003da70c((u32 *) (((u8 *) work_ptr) + ((s32) ((((u32 *) frame.slot_30)[0] * (-7)) * 4))), work_ptr, work_ptr, frame.slot_56);
      cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) (((s32) ((__INTPTR_TYPE__) ((void *) (((u8 *) work_ptr) + (((u8 *) ((__INTPTR_TYPE__) (((u32 *) frame.slot_30)[0] * (-0x1c)))) - value2_bytes))))) >> 2) * 0xb6db6db7u))));
      GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 0x1c)));
      if (cursor != 0)
      {
        offset_ptr = (u32 *) ((((u8 *) work_ptr) + ((s32) ((((u32 *) frame.slot_30)[0] * (-7)) * 4))) + (-28));
        walk_ptr = 0;
        call_ptr = offset_ptr;
        position_ptr = work_ptr;
        while (1)
        {
          work_ptr = (u32 *) (((u8 *) work_ptr) + (-28));
          *work_ptr = *call_ptr;
          FUN_003d9fdc((u32 *) (((u8 *) position_ptr) + (-24)), (u32 *) (((u8 *) offset_ptr) + 4));
          walk_ptr = walk_ptr + 1;
          FUN_003dac3c((u32 *) (((u8 *) position_ptr) + (-12)), (u32 *) (((u8 *) offset_ptr) + 16));
          call_ptr = (u32 *) (((u8 *) call_ptr) + (-28));
          if (cursor == walk_ptr)
            break;
          offset_ptr = offset_ptr + (-7);
          position_ptr = position_ptr + (-7);
        }

      }
      FUN_003dadec(value2, value2 + (((u32 *) frame.slot_30)[0] * 0x1c), &frame.slot_50);
    }
    else
    {
      FUN_fix61c1ca_003da5b0(work_ptr, ((u32 *) frame.slot_30)[0] + (((s32) ((__INTPTR_TYPE__) cursor)) * 0x49249249), &frame.slot_50, &frame.slot_57);
      walk_ptr = GT_LOAD_P(void, object->voidptr_4) + ((((u32 *) frame.slot_30)[0] + (((s32) ((__INTPTR_TYPE__) cursor)) * 0x49249249)) * 0x1c);
      GT_STORE_P(object->ptr_4 , (void *) walk_ptr);
      FUN_003da44c(value2, work_ptr, walk_ptr, &frame.slot_58);
      GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 4)));
      FUN_003dadec(value2, work_ptr, &frame.slot_50);
    }
    FUN_003d97c8(frame.slot_40, GT_LOAD_P(void, frame.slot_3c), &frame.slot_5f);
    if (frame.slot_40 != 0)
    {
      FUN_00331254((s32) ((__INTPTR_TYPE__) frame.slot_40));
    }
    FUN_003d97b8(frame.slot_4c, GT_LOAD_P(void, frame.slot_48), &frame.slot_60);
    if (frame.slot_4c == 0)
    {
      return;
    }
    FUN_00331254((s32) ((__INTPTR_TYPE__) frame.slot_4c));
    return;
  }
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, object->voidptr_4)) - ((u8 *) walk_ptr)) >> 2));
  scan_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) cursor)) * (-0x49249249)));
  frame.slot_54 = (u32) ((__UINTPTR_TYPE__) scan_ptr);
  if (((((s32) ((__INTPTR_TYPE__) cursor)) * 0x49249249) + 0x9249249U) < ((u32) ((__UINTPTR_TYPE__) value3)))
  {
    FUN_00356ddc(gen_str_0049dabc);
  }
  aux_ptr = (void *) frame.slot_30;
  if (value3 <= scan_ptr)
  {
    aux_ptr = &frame.slot_54;
  }
  temp_ptr = scan_ptr + (*aux_ptr);
  cursor = (void *) ((__INTPTR_TYPE__) (-4));
  if (scan_ptr <= temp_ptr)
  {
    offset = 0;
    cursor = 0;
    if (temp_ptr == 0)
      goto label_1;
    cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 0x1c));
  }
  offset = FUN_73c9_00331da0(cursor);
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  label_1:
  range_ptr = (void *) FUN_003da18c(walk_ptr, value2, offset, &frame.slot_59);

  FUN_fix61c1ca_003da2f0(range_ptr, ((u32 *) frame.slot_30)[0], object4, &frame.slot_5a);
  range_ptr = (void *) FUN_9ca3_003da18c(value2, GT_LOAD_P(void, object->voidptr_4), ((u8 *) range_ptr) + (((u32 *) frame.slot_30)[0] * 0x1c), &frame.slot_5b);
  FUN_003d97d8(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_5c);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (offset + cursor));
  GT_STORE_P(object->ptr_4 , (void *) range_ptr);
  object->s32_0 = offset;
  return;
}

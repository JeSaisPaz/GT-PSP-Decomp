/* GT PSP EBOOT 0x003dbb84 - leaf helper */
#include "p2r9g_b15_00.h"
void fn_str_vector_m_fill_insert_003dbb84(Arg0Object_5539d4 *object, void *value2, void *value3, Arg3Object_df138b *object4)
{
  Frame_003dbb84 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  void *cursor;
  void *call_ptr;
  u16 *data_ptr;
  void *work_ptr;
  u16 *state_ptr;
  u16 *value_ptr;
  s32 offset;
  u16 *context_ptr;
  void *scan_ptr;
  u16 *walk_ptr;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 == 0)
  {
    return;
  }
  if (((u32) ((__UINTPTR_TYPE__) value3)) <= ((u32) ((((u8 *) GT_LOAD_P(void, object->voidptr_8)) - ((u8 *) GT_LOAD_P(void, object->voidptr_4))) >> 4)))
  {
    offset = object4->s32_8;
    scan_ptr = (void *) ((__INTPTR_TYPE__) ((offset - object4->s32_4) >> 2));
    frame.slot_40[0] = object4->u16_0;
    frame.slot_3c = 0;
    work_ptr = 0;
    call_ptr = 0;
    GT_STORE_P(frame.slot_38 , 0);
    frame.slot_34 = 0;
    if ((((s32) ((__INTPTR_TYPE__) scan_ptr)) * (-0x49249249)) != 0)
    {
      work_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) scan_ptr)) << 2));
      call_ptr = (void *) FUN_00331da0(work_ptr);
      offset = object4->s32_8;
    }
    frame.slot_34 = ((u32) ((__UINTPTR_TYPE__) call_ptr)) + ((u32) ((__UINTPTR_TYPE__) work_ptr));
    frame.slot_3c = (s32) ((__INTPTR_TYPE__) call_ptr);
    GT_STORE_P(frame.slot_38 , (void *) call_ptr);
    GT_STORE_P(frame.slot_38 , (void *) FUN_ea2f_fix8e1d41_003daad8(GT_LOAD_P(void, object4->voidptr_4), offset, call_ptr, &frame.slot_4f));
    value_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) value_ptr) - value2_bytes) >> 4));
    if (((u32 *) frame.slot_30)[0] < ((u32) ((__UINTPTR_TYPE__) cursor)))
    {
      FUN_003daf64((u16 *) (((u8 *) value_ptr) + ((s32) ((((u32 *) frame.slot_30)[0] * (-8)) * 2))), value_ptr, value_ptr, frame.slot_48);
      call_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) ((void *) (((u8 *) value_ptr) + (((u8 *) ((__INTPTR_TYPE__) (((u32 *) frame.slot_30)[0] * (-0x10)))) - value2_bytes))))) >> 4));
      GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 0x10)));
      if (call_ptr != 0)
      {
        data_ptr = (u16 *) ((((u8 *) value_ptr) + ((s32) ((((u32 *) frame.slot_30)[0] * (-8)) * 2))) + (-16));
        scan_ptr = 0;
        state_ptr = data_ptr;
        context_ptr = value_ptr;
        while (1)
        {
          value_ptr = (u16 *) (((u8 *) value_ptr) + (-16));
          *value_ptr = *state_ptr;
          scan_ptr = scan_ptr + 1;
          FUN_003db848((u16 *) (((u8 *) context_ptr) + (-12)), (u16 *) (((u8 *) data_ptr) + 4));
          state_ptr = (u16 *) (((u8 *) state_ptr) + (-16));
          if (scan_ptr == call_ptr)
            break;
          data_ptr = (u16 *) (((u8 *) data_ptr) + (-16));
          context_ptr = (u16 *) (((u8 *) context_ptr) + (-16));
        }

      }
      FUN_003dbb18(value2, value2 + (((u32 *) frame.slot_30)[0] * 0x10), frame.slot_40);
    }
    else
    {
      FUN_003db33c(value_ptr, ((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) cursor)), frame.slot_40, &frame.slot_49);
      call_ptr = GT_LOAD_P(void, object->voidptr_4) + (((s32) (((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) cursor)))) * 0x10);
      GT_STORE_P(object->ptr_4 , (void *) call_ptr);
      FUN_003db244(value2, value_ptr, call_ptr, &frame.slot_4a);
      GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 0x10)));
      FUN_003dbb18(value2, value_ptr, frame.slot_40);
    }
    FUN_003d97d8(frame.slot_3c, GT_LOAD_P(void, frame.slot_38), &frame.slot_50);
    if (frame.slot_3c == 0)
    {
      return;
    }
    FUN_00331254((s32) ((__INTPTR_TYPE__) frame.slot_3c));
    return;
  }
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, object->voidptr_4)) - ((u8 *) call_ptr)) >> 4));
  frame.slot_44 = (u32) ((__UINTPTR_TYPE__) cursor);
  if ((0xfffffff - ((s32) ((__INTPTR_TYPE__) cursor))) < ((u32) ((__UINTPTR_TYPE__) value3)))
  {
    FUN_00356ddc(gen_str_0049dabc);
  }
  aux_ptr = (void *) frame.slot_30;
  if (value3 <= cursor)
  {
    aux_ptr = &frame.slot_44;
  }
  temp_ptr = cursor + (*aux_ptr);
  scan_ptr = (void *) ((__INTPTR_TYPE__) (-0x10));
  if (cursor <= temp_ptr)
  {
    offset = 0;
    scan_ptr = 0;
    if (temp_ptr == 0)
      goto label_1;
    scan_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 0x10));
  }
  offset = FUN_73c9_00331da0(scan_ptr);
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  label_1:
  walk_ptr = (void *) FUN_003db054(call_ptr, value2, offset, &frame.slot_4b);

  FUN_fix61c1ca_003db14c(walk_ptr, ((u32 *) frame.slot_30)[0], object4, &frame.slot_4c);
  walk_ptr = (void *) FUN_9ca3_003db054(value2, GT_LOAD_P(void, object->voidptr_4), ((u8 *) walk_ptr) + (((u32 *) frame.slot_30)[0] * 0x10), &frame.slot_4d);
  FUN_003d9878(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_4e);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (offset + scan_ptr));
  GT_STORE_P(object->ptr_4 , (void *) walk_ptr);
  object->s32_0 = offset;
  return;
}

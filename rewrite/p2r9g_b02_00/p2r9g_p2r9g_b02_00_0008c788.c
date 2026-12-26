/* GT PSP EBOOT 0x0008c788 - leaf helper */
#include "p2r9g_b02_00.h"
u32 p2r9g_p2r9g_b02_00_0008c788(Arg0Object_3568a2 *object)
{
  Frame_0008c788 frame;
  u8 word;
  u8 value;
  u8 data_word;
  u8 field_value;
  u8 raw_word;
  LocalView_p2r9g_b02_00_0008c788_tmp *aux_ptr;
  void *temp_ptr;
  void *stored;
  u32 bits;
  void *call_ptr;
  s32 offset;
  s32 delta;
  LocalView_p2r9g_b02_00_0008c788_tmp7 *object_ptr;
  LocalView_p2r9g_b02_00_0008c788_tmp *item_ptr;
  void *data_ptr;
  void *work_ptr;
  void *state_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c788_tmp7, object->ptr_0);
  data_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
  field_value = (((u32) ((__UINTPTR_TYPE__) data_ptr)) & 0xff) == 0;
  raw_word = ((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 8) & 0xff) == 0;
  data_word = ((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x10) & 0xff) == 0;
  value = (((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x18) == 0;
  if (((field_value && raw_word) && data_word) && value)
  {
    FUN_0008c068(object);
  }
  work_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_e8);
  state_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_ec);
  item_ptr = (LocalView_p2r9g_b02_00_0008c788_tmp *) ((__INTPTR_TYPE__) ((((((u32) ((__UINTPTR_TYPE__) state_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x18)));
  delta = 0;
  call_ptr = 0;
  if (0 < ((s32) ((((((u32) ((__UINTPTR_TYPE__) work_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x18))))
  {
    call_ptr = (void *) FUN_0008be08(item_ptr, frame.slot_40);
    offset = 1;
    delta = frame.slot_40[0];
    while (1)
    {
      work_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_e8);
      word = ((s32) ((((((u32) ((__UINTPTR_TYPE__) work_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x18))) <= offset;
      offset = offset + 1;
      if (word)
        break;
      work_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_28);
      bits = item_ptr->u32_2c;
      FUN_fix8d4ec2_00375bac(call_ptr, (((((u32) ((__UINTPTR_TYPE__) work_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x18), (((bits << 0x18) | (((bits >> 8) & 0xff) << 0x10)) | (((bits >> 0x10) & 0xff) << 8)) | (bits >> 0x18));
      GT_STORE_P(item_ptr->voidptr_28 , (void *) ((__INTPTR_TYPE__) ((((((u32) ((__UINTPTR_TYPE__) call_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18))));
      call_ptr = (void *) FUN_252f_0008be08(((void *) item_ptr) + 0x20, frame.slot_40);
      delta = delta + frame.slot_40[0];
      item_ptr = ((void *) item_ptr) + 0x20;
    }

  }
  work_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_f0);
  state_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_f4);
  item_ptr = (LocalView_p2r9g_b02_00_0008c788_tmp *) ((__INTPTR_TYPE__) ((((((u32) ((__UINTPTR_TYPE__) state_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x18)));
  if (0 < ((s32) ((((((u32) ((__UINTPTR_TYPE__) work_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x18))))
  {
    if (call_ptr != 0)
    {
      work_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      bits = item_ptr->u32_c;
      FUN_fix8d4ec2_00375bac(call_ptr, (((((u32) ((__UINTPTR_TYPE__) work_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x18), (((bits << 0x18) | (((bits >> 8) & 0xff) << 0x10)) | (((bits >> 0x10) & 0xff) << 8)) | (bits >> 0x18));
      GT_STORE_P(item_ptr->voidptr_8 , (void *) ((__INTPTR_TYPE__) ((((((u32) ((__UINTPTR_TYPE__) call_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18))));
    }
    work_ptr = (void *) FUN_0008be40(item_ptr, frame.slot_40);
    offset = 1;
    delta = delta + frame.slot_40[0];
    while (1)
    {
      call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_f0);
      word = ((s32) ((((((u32) ((__UINTPTR_TYPE__) call_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18))) <= offset;
      offset = offset + 1;
      if (word)
        break;
      call_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_18);
      bits = item_ptr->u32_1c;
      FUN_fix8d4ec2_00375bac(work_ptr, (((((u32) ((__UINTPTR_TYPE__) call_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18), (((bits << 0x18) | (((bits >> 8) & 0xff) << 0x10)) | (((bits >> 0x10) & 0xff) << 8)) | (bits >> 0x18));
      GT_STORE_P(item_ptr->voidptr_18 , (void *) ((__INTPTR_TYPE__) ((((((u32) ((__UINTPTR_TYPE__) work_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x18))));
      work_ptr = (void *) FUN_0008be40(((void *) item_ptr) + 0x10, frame.slot_40);
      delta = delta + frame.slot_40[0];
      item_ptr = ((void *) item_ptr) + 0x10;
    }

  }
  state_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
  data_ptr = (void *) ((__INTPTR_TYPE__) (((((((u32) ((__UINTPTR_TYPE__) state_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x18)) - delta));
  stored = (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) data_ptr)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x18)));
  GT_STORE_P(object_ptr->voidptr_c , stored);
  if (((field_value && raw_word) && data_word) && value)
  {
    return FUN_0008c554(object);
  }
  return gt_u32_from_ptr(stored);
}

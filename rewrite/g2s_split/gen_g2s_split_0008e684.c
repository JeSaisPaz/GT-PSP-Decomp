/* GT PSP EBOOT 0x0008e684 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0008e684(Arg0Object_ac3371 *value)
{
  Frame_0008e684 frame;
  LocalView_g2s_split_0008e684_tmp *object_ptr;
  u32 offset;
  u32 result;
  u32 call_result;
  LocalView_g2s_split_0008e684_tmp5 *item_ptr;
  u32 word;
  u32 data_word;
  u32 out_value;
  u32 delta;
  u32 *aux_ptr;
  void *temp_ptr;
  u8 *call_ptr;
  temp_ptr = ((void *) value) + 8;
  object_ptr = (void *) FUN_0008b548(temp_ptr);
  offset = object_ptr->u32_e8;
  offset = (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18);
  item_ptr = (LocalView_g2s_split_0008e684_tmp5 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((offset * 4) + 0x1e) & 0xfffffff0) - (u8 *) frame.slot_60)));
  aux_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_60)));
  FUN_000f4bac(value->u32_94, ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_60))), offset);
  frame.slot_50 = 0x7fffffff;
  if (0 < ((s32) offset))
  {
    delta = 0;
    do
    {
      out_value = *aux_ptr;
      result = FUN_0008cc5c(temp_ptr, delta);
      call_result = FUN_0008cb20(temp_ptr, delta);
      FUN_0009204c(out_value, result, call_result);
      item_ptr = (void *) FUN_0008cac0(temp_ptr, delta);
      word = item_ptr->u32_10;
      delta = delta + 1;
      word = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
      if (((s32) word) < ((s32) frame.slot_50))
      {
        data_word = word;
      }
      else
      {
        data_word = frame.slot_50;
      }
      if (0 < ((s32) word))
      {
        frame.slot_50 = data_word;
      }
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    }
    while (offset != delta);
  }
  offset = object_ptr->u32_e0;
  delta = object_ptr->u32_68;
  offset = (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18);
  if (((s32) offset) < ((s32) frame.slot_50))
  {
  }
  else
  {
    offset = frame.slot_50;
  }
  if (((((delta << 0x18) | (((delta >> 8) & 0xff) << 0x10)) | (((delta >> 0x10) & 0xff) << 8)) | (delta >> 0x18)) == 1)
  {
    offset = offset + 0xb4;
    FUN_0008d460(((void *) value) + 0x14);
  }
  FUN_000d25dc(frame.slot_60);
  FUN_0008c478(temp_ptr, frame.slot_60);
  FUN_000d21a4(value->s32_8c + 4, frame.slot_60);
  item_ptr = (void *) FUN_0008b548(temp_ptr);
  delta = item_ptr->u32_68;
  if (((((delta << 0x18) | (((delta >> 8) & 0xff) << 0x10)) | (((delta >> 0x10) & 0xff) << 8)) | (delta >> 0x18)) == 1)
  {
    FUN_000d0dc8((void *) (((u8 *) GT_LOAD_P(void, value->voidptr_8c)) + 4), 1);
  }
  FUN_000d1cf0(frame.slot_60);
  delta = object_ptr->u32_a4;
  result = FUN_000d6030(value->u32_8c, (((delta << 0x18) | (((delta >> 8) & 0xff) << 0x10)) | (((delta >> 0x10) & 0xff) << 8)) | (delta >> 0x18));
  FUN_000d6088(value->u32_8c, result);
  FUN_0008c448(temp_ptr, value->u32_98);
  FUN_0008c418(temp_ptr, value->u32_9c);
  FUN_000d6d00(value->u32_8c, offset);
  offset = object_ptr->u32_bc;
  FUN_0009d9cc(value->u32_90, (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18));
  offset = object_ptr->u32_cc;
  delta = object_ptr->u32_d8;
  FUN_000948b4(value->u32_94, (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18), (((delta << 0x18) | (((delta >> 8) & 0xff) << 0x10)) | (((delta >> 0x10) & 0xff) << 8)) | (delta >> 0x18));
  offset = object_ptr->u32_d8;
  call_ptr = 0;
  while (1)
  {
    if (((s32) (((u32) ((s32) ((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)))))) <= ((s32) (((u32) ((__UINTPTR_TYPE__) call_ptr)))))
      break;
    offset = object_ptr->u32_dc;
    offset = *((u32 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) call_ptr)) * 0x20) + ((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)))));
    FUN_0008e1e0(value, object_ptr, call_ptr, (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18), value->u32_8c, value->u32_94, 0);
    offset = object_ptr->u32_d8;
    call_ptr = ((void *) call_ptr) + 1;
  }

  GT_LOAD_FN(Vcall_0008e684_1, GT_LOAD_P(Vtable_0008e684_obj1, ((LocalView_g2s_split_0008e684_obj1 *) GT_LOAD_P(void, value->voidptr_94))->ptr_0)->ptr_1c)(((LocalView_g2s_split_0008e684_obj1 *) GT_LOAD_P(void, value->voidptr_94)));
  return;
}

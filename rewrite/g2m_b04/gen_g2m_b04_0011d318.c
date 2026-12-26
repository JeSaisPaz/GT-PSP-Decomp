/* GT PSP EBOOT 0x0011d318 - leaf helper */
#include "g2m_b04.h"
#include "../include/gt_fpu.h"
void gen_g2m_b04_0011d318(Arg0Object_30ed8a *value)
{
  Frame_0011d318 frame;
  Vtable_0011d318_tmp *object_ptr;
  LocalView_g2m_b04_0011d318_ptr *item_ptr;
  void *cursor;
  void *scan_ptr;
  s32 offset;
  FUN_00122440(0.0f, 0.0f, ((void *) value) + 0x10);
  FUN_00122440(0.0f, 0.0f, ((void *) value) + 0x3c);
  FUN_00122440(0.0f, 0.0f, ((void *) value) + 0xc0);
  FUN_00122440(0.0f, 0.0f, ((void *) value) + 0xec);
  FUN_00122384(0.0f, ((void *) value) + 0x118);
  FUN_00122384(0.0f, ((void *) value) + 0x174);
  item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b04_0011d318_ptr, value->ptr_8)->voidptr_244);
  if (item_ptr == 0)
  {
    value->f32_1d0 = GenBitsF32((u32) 0);
    value->f32_1dc = GenBitsF32((u32) 0);
    value->f32_1d4 = GenBitsF32((u32) 0);
    value->f32_1d8 = GenBitsF32((u32) 0);
  }
  else
  {
    GT_LOAD_FN(Vcall_0011d318_2, GT_LOAD_P(Vtable_0011d318_ptr, item_ptr->ptr_0)->ptr_24)(&frame.slot_30, item_ptr);
    value->f32_1d0 = GenBitsF32((u32) frame.slot_30);
    value->f32_1dc = GenBitsF32((u32) frame.slot_24);
    value->f32_1d4 = GenBitsF32((u32) frame.slot_2c);
    value->f32_1d8 = GenBitsF32((u32) frame.slot_28);
  }
  offset = 0;
  object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1e0);
  cursor = (Arg0Object_30ed8a *) (((u8 *) value) + 0x1e0);
  scan_ptr = (Arg0Object_30ed8a *) (((u8 *) value) + 0x264);
  while (1)
  {
    offset = offset + 1;
    GT_LOAD_FN(Vcall_0011d318_1, object_ptr->ptr_10)(0.0f, cursor);
    GT_LOAD_FN(Vcall_0011d318_1, GT_LOAD_P(Vtable_0011d318_obj1, ((LocalView_g2m_b04_0011d318_obj1 *) (((u8 *) value) + 0x264))->ptr_0)->ptr_10)(0.0f, scan_ptr);
    if (offset == 3)
      break;
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_20c);
    value = (Arg0Object_30ed8a *) (((u8 *) value) + 0x2c);
    cursor = cursor + 0x2c;
    scan_ptr = scan_ptr + 0x2c;
  }

  return;
}

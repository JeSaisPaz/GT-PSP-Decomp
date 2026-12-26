/* GT PSP EBOOT 0x0011cba8 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011cba8(Arg0Object_32356a *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  (void) value2;
  Frame_0011cba8 frame;
  LocalView_b04_course_02_0011cba8_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_0011cba8_ptr, value->ptr_8)->voidptr_244);
  if (object_ptr == 0)
  {
    value->f32_c = GenBitsF32((u32) 0);
    value->f32_18 = GenBitsF32((u32) 0);
    value->f32_10 = GenBitsF32((u32) 0);
    value->f32_14 = GenBitsF32((u32) 0);
  }
  else
  {
    GT_LOAD_FN(Vcall_0011cba8_1, GT_LOAD_P(Vtable_0011cba8_ptr, object_ptr->ptr_0)->ptr_24)(&frame.slot_20, object_ptr, gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
    value->f32_c = GenBitsF32((u32) frame.slot_20);
    value->f32_18 = GenBitsF32((u32) frame.slot_14);
    value->f32_10 = GenBitsF32((u32) frame.slot_1c);
    value->f32_14 = GenBitsF32((u32) frame.slot_18);
  }
  FUN_00122384(((void *) value) + 0x1c, 0.0f);
  FUN_00122384(((void *) value) + 0x48, 0.0f);
  FUN_00122384(((void *) value) + 0x74, 0.0f);
  FUN_00122384(((void *) value) + 0xa0, 0.0f);
  FUN_00122384(((void *) value) + 0xcc, 0.0f);
  return;
}

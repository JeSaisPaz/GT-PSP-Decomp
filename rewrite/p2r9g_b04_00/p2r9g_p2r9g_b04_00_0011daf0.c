/* GT PSP EBOOT 0x0011daf0 - leaf helper */
#include "p2r9g_b04_00.h"
Arg0Object_92bb5d *p2r9g_p2r9g_b04_00_0011daf0(Arg0Object_92bb5d *object, Arg1Object_2a9c80 *value2, s32 value3)
{
  Frame_0011daf0 frame;
  u8 *aux_ptr;
  s32 state;
  aux_ptr = GT_LOAD_P(void, gen_ptr_0048687c);
  object->f32_0 = GenBitsF32((u32) 0);
  object->f32_4 = GenBitsF32((u32) 0);
  object->f32_8 = GenBitsF32((u32) 0);
  object->f32_c = GenBitsF32((u32) 0);
  object->f32_10 = GenBitsF32((u32) 0);
  object->f32_14 = GenBitsF32((u32) 0);
  object->f32_18 = GenBitsF32((u32) 0x42480000);
  GT_STORE_P(object->ptr_1c , (void *) ((void *) aux_ptr));
  object->f32_18 = value2->f32_1f8;
  state = FUN_0011c74c(value2, value3);
  if (state == 1)
  {
    if (value3 < 0x1e)
    {
      GT_LOAD_FN(Vcall_0011daf0_1, GT_LOAD_P(Vtable_0011daf0_obj1, ((LocalView_p2r9g_b04_00_0011daf0_obj1 *) GT_LOAD_P(void, value2->voidptr_244))->ptr_0)->ptr_c8)(&frame.slot_40, GT_LOAD_P(void, value2->voidptr_244), value3);
      object->f32_8 = GenBitsF32((u32) frame.slot_38);
      object->f32_4 = GenBitsF32((u32) frame.slot_3c);
      object->f32_c = GenBitsF32((u32) frame.slot_34);
      object->f32_0 = GenBitsF32((u32) frame.slot_40);
      object->f32_14 = GenBitsF32((u32) frame.slot_2c);
      object->f32_10 = GenBitsF32((u32) frame.slot_30);
      object->f32_18 = GenBitsF32((u32) frame.slot_28);
      if (value3 == 6)
      {
        object->f32_c = GenBitsF32((u32) 0xbdcccccd);
        object->f32_8 = GenAddF((float) object->f32_8, 3.4f);
        object->f32_4 = GenAddF((float) object->f32_4, 0.8f);
      }
      if (((float) object->f32_18) <= 0.0f)
      {
        object->f32_18 = value2->f32_1f8;
      }
    }
  }
  else
    if (value3 < 0x1e)
  {
    state = FUN_0011c0f4(value2, value3);
    if (state == 1)
    {
      object->f32_4 = GenBitsF32((u32) 0x3f800000);
      object->u32_1c = (((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 0xfffffffe) | 0x14;
      object->f32_0 = GenBitsF32((u32) 0);
      object->f32_8 = GenBitsF32((u32) 0);
    }
  }
  return object;
}

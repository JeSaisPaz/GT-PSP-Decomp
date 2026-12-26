/* GT PSP EBOOT 0x0012d3d0 - leaf helper */
#include "b04_course_04.h"
void *gen_b04_course_04_0012d3d0(u32 value, Arg1Object_1a6c0d *object2)
{
  Frame_0012d3d0 frame;
  LocalView_b04_course_04_0012d3d0_tmp *object_ptr;
  void *aux_ptr;
  u64 result;
  result = FUN_0012c074(0x29, value);
  if ((((s32) result) != (-1)) || ((aux_ptr = 0, ((s32) (((u64) result) >> 0x20)) != (-1))))
  {
    aux_ptr = FUN_e85b_001323fc();
    object_ptr = FUN_91c7_00132584(aux_ptr, result, &frame);
    if (object_ptr == 0)
    {
      aux_ptr = 0;
    }
    else
    {
      object2->f32_4 = GenBitsF32((u32) frame.slot_4c);
      object2->f32_8 = GenBitsF32((u32) frame.slot_48);
      object2->f32_c = GenBitsF32((u32) frame.slot_44);
      object2->f32_10 = GenBitsF32((u32) frame.slot_40);
      object2->f32_14 = GenBitsF32((u32) frame.slot_3c);
      object2->u32_0 = frame.slot_50;
      object_ptr = FUN_e85b_001323fc();
      aux_ptr = FUN_00133d90(object_ptr->u32_1ec, frame.slot_38);
      FUN_00377b6c(((void *) object2) + 0x18, aux_ptr);
      object_ptr = FUN_e85b_001323fc();
      aux_ptr = FUN_00133d90(object_ptr->u32_1ec, frame.slot_34);
      FUN_00377b6c(((void *) object2) + 0x20, aux_ptr);
      object_ptr = FUN_e85b_001323fc();
      aux_ptr = FUN_00133d90(object_ptr->u32_1ec, frame.slot_30);
      FUN_00377b6c(((void *) object2) + 0x28, aux_ptr);
      object_ptr = FUN_e85b_001323fc();
      aux_ptr = FUN_00133d90(object_ptr->u32_1ec, frame.slot_2c);
      FUN_00377b6c(((void *) object2) + 0x30, aux_ptr);
      object_ptr = FUN_e85b_001323fc();
      aux_ptr = FUN_00133d90(object_ptr->u32_1ec, frame.slot_28);
      FUN_00377b6c(((void *) object2) + 0x38, aux_ptr);
      object_ptr = FUN_e85b_001323fc();
      aux_ptr = FUN_00133d90(object_ptr->u32_1ec, frame.slot_24);
      FUN_00377b6c(((void *) object2) + 0x40, aux_ptr);
      aux_ptr = (void *) 1;
      object2->u16_4e = frame.slot_1c;
      object2->u8_48 = frame.slot_1a;
      object2->u8_49 = frame.slot_19;
      object2->u8_4a = frame.slot_18;
      object2->u8_4b = frame.slot_17;
      object2->u8_4c = frame.slot_16;
    }
  }
  return aux_ptr;
}

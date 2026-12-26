/* GT PSP EBOOT 0x0007e33c - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_0007e33c(Arg0Object_c76783 *object, void *value2, s32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  Frame_0007e33c frame;
  LocalView_p3_alclean_01_0007e33c_tmp *object_ptr;
  object_ptr = (value3 * 0x24) + value2;
  FUN_003a1174(object, ((value3 * 0x24) + value2) + 0x46c);
  frame.slot_40 = -0.5f;
  if (value4 == '\0')
  {
    frame.slot_40 = 0.5f;
  }
  frame.slot_40 = GenMulF(frame.slot_40, *((float *) (((value3 * 0xb8) + value2) + 0x1c0)));
  frame.slot_3c = 0.0f;
  frame.slot_38 = 0.0f;
  frame.slot_34 = 0;
  FUN_00348a94(gt_fpu_from_bits(object_ptr->u32_458), gt_fpu_from_bits(object_ptr->u32_460), gt_fpu_from_bits(object_ptr->u32_45c), frame.slot_30);
  FUN_00347af8(frame.slot_30, &frame.slot_40);
  object->f32_0 = GenAddF(object->f32_0, frame.slot_40);
  object->f32_8 = GenAddF(object->f32_8, frame.slot_38);
  object->f32_4 = GenAddF(object->f32_4, frame.slot_3c);
  return;
}

/* GT PSP EBOOT 0x000c3948 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000c3948(u32 value, Arg1Object_765d13 *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  Frame_000c3948 frame;
  u8 word;
  LocalView_p3_alclean_02_000c3948_ptr *object_ptr;
  s32 offset;
  s32 delta;
  u32 data_word;
  float value_f;
  u32 state;
  (void) value;
  value2->f32_c = GenBitsF32((u32) 0x3f800000);
  FUN_00356668(0, frame.slot_90, value2, 0, 0);
  FUN_00356668(1, frame.slot_80, frame.slot_90, 0, 0);
  value_f = 255.0f;
  if (frame.slot_78 < 8.0f)
  {
    frame.slot_78 = GenMulF(frame.slot_78, 0.125f);
    value_f = 0.0f;
    if ((0.0f <= frame.slot_78) && ((value_f = 255.0f, frame.slot_78 <= 1.0f)))
    {
      value_f = GenMulF(frame.slot_78, 255.0f);
    }
  }
  state = (u32) gt_fpu_trunc_w(value_f);
  if (2.1474836e+09f <= value_f)
  {
    state = gt_fpu_trunc_w(GenSubF(value_f, 2.1474836e+09f)) | 0x80000000;
  }
  data_word = 0xffffffff;
  if (state < 0x100)
  {
    data_word = (state << 0x18) | 0xffffff;
  }
  object_ptr = FUN_003510e0(0x60);
  FUN_00352a00(0);
  offset = 3;
  do
  {
    word = offset != 0;
    offset = offset + (-1);
  }
  while (word);
  delta = 0;
  offset = 0;
  while (1)
  {
    delta = delta + 1;
    *((u32 *) (((u8 *) (((void *) value2) + offset)) + 0xc)) = 0x3f800000;
    FUN_003567f0(((u8 *) (&frame.slot_70)) + offset, ((void *) value2) + offset);
    if (delta == 4)
      break;
    offset = delta * 0x10;
  }

  object_ptr->u32_8 = data_word;
  if (value3 == '\0')
  {
    object_ptr->u32_0 = 0x3f800000;
    object_ptr->u32_4 = 0x3f800000;
    object_ptr->u32_c = frame.slot_70;
    object_ptr->u32_10 = frame.slot_6c;
    object_ptr->u32_18 = 0;
    object_ptr->u32_14 = frame.slot_68;
    object_ptr->u32_1c = 0x3f800000;
    object_ptr->u32_20 = data_word;
    object_ptr->u32_24 = frame.slot_60;
    object_ptr->u32_28 = frame.slot_5c;
    object_ptr->u32_30 = 0x3f800000;
    object_ptr->u32_2c = frame.slot_58;
    object_ptr->u32_34 = 0;
    object_ptr->u32_38 = data_word;
    object_ptr->u32_3c = frame.slot_40;
    object_ptr->u32_40 = frame.slot_3c;
    object_ptr->u32_50 = data_word;
    object_ptr->u32_44 = frame.slot_38;
    object_ptr->u32_48 = 0;
  }
  else
  {
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0x3f800000;
    object_ptr->u32_c = frame.slot_70;
    object_ptr->u32_10 = frame.slot_6c;
    object_ptr->u32_18 = 0x3f800000;
    object_ptr->u32_14 = frame.slot_68;
    object_ptr->u32_1c = 0x3f800000;
    object_ptr->u32_20 = data_word;
    object_ptr->u32_24 = frame.slot_60;
    object_ptr->u32_28 = frame.slot_5c;
    object_ptr->u32_30 = 0;
    object_ptr->u32_2c = frame.slot_58;
    object_ptr->u32_34 = 0;
    object_ptr->u32_38 = data_word;
    object_ptr->u32_3c = frame.slot_40;
    object_ptr->u32_40 = frame.slot_3c;
    object_ptr->u32_48 = 0x3f800000;
    object_ptr->u32_44 = frame.slot_38;
    object_ptr->u32_50 = data_word;
  }
  object_ptr->u32_4c = 0;
  object_ptr->u32_54 = frame.slot_50;
  object_ptr->u32_58 = frame.slot_4c;
  object_ptr->u32_5c = frame.slot_48;
  FUN_003529a0();
  FUN_00352510();
  FUN_003515f8(object_ptr);
  FUN_003516a0(0, 0, 0x103, 0, 3, 0x103);
  FUN_00351588(4, 4);
  FUN_00352940();
  return;
}

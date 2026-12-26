/* GT PSP EBOOT 0x003026b8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_003026b8(float value, float value2, GenObj_2c_retry_arg2_76641d *object3, u32 value4, GenObj_2c_retry_arg4_7e0ab9 *object5, s32 value6, u32 value7, u32 value8)
{
  GenFrame_003026b8 frame;
  volatile u8 gt_stack_pad[40];
  (void) gt_stack_pad[0];
  float fvalue;
  u32 word;
  u32 *handle;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  u64 result;
  handle = ((void *) object5) + 0xc;
  fvalue = GenBitsF32((u32) object5->f_4);
  word = object5->f_8;
  object3->f_0 = object5->f_0;
  object3->f_4 = fvalue;
  object3->f_8 = word;
  frame.f_4c = value4;
  frame.f_48 = value7;
  frame.f_44 = value8;
  frame.f_60 = gen_callee_b64d1a_003aa264(handle, object5);
  gen_callee_b35193_003aa2b0(((void *) object3) + 0xc, (s32) frame.f_60, (s32) (((u64) frame.f_60) >> 0x20));
  fvalue = GenBitsF32((u32) object5->f_34);
  object3->f_68 = 0;
  object3->f_60 = fvalue;
  fvalue = gen_callee_9560af_0030203c(value, value2, object3, object5, value6);
  object3->f_64 = fvalue;
  object3->f_6c = ((frame.f_48 & 0x3ff) << 0xc) | 0xffc00fff;
  gen_callee_0b260e_003022bc(object3, value6, frame.f_4c);
  fvalue4 = (float) object5->f_28;
  fvalue = GenBitsF32((u32) 1);
  if (fvalue4 != 0.0f)
  {
    gen_callee_602ee1_0030162c(object5, &frame.f_78, &frame.f_6c);
    object3->f_70 = frame.f_78;
    frame.f_50 = value6 + 0x38;
    object3->f_74 = frame.f_74;
    object3->f_78 = frame.f_70;
    result = gen_callee_b64d1a_003aa264(handle, &frame.f_78);
    frame.f_60 = result;
    gen_callee_b35193_003aa2b0(((void *) object3) + 0x7c, (s32) result, (s32) (((u64) result) >> 0x20));
    fvalue = GenBitsF32((u32) object5->f_38);
    object3->f_d8 = fvalue4;
    object3->f_d0 = fvalue;
    fvalue2 = (float) gen_callee_487fd8_fix90c74c_003b7ec4(&object3->f_70, frame.f_50);
    fvalue3 = (float) gen_callee_9f15a8_003b7ec4(((void *) object3) + 0x7c, value6 + 0x50);
    object3->f_d4 = GenAddF(fvalue2, fvalue3);
    object3->f_dc = ((frame.f_44 & 0xfff) | ((frame.f_48 & 0x3ff) << 0xc)) | 0xffc00000;
    gen_callee_0b260e_003022bc(&object3->f_70, value6, frame.f_4c);
    object3->f_e0 = frame.f_6c;
    object3->f_e8 = frame.f_64;
    object3->f_e4 = frame.f_68;
    result = gen_callee_b64d1a_003aa264(handle, &frame.f_6c);
    frame.f_60 = result;
    gen_callee_bf663c_003aa2b0(((void *) object3) + 236, (s32) result, (s32) (((u64) result) >> 0x20));
    fvalue = GenBitsF32((u32) object5->f_3c);
    object3->f_148 = fvalue4;
    object3->f_140 = fvalue;
    fvalue4 = (float) gen_callee_f828ba_fixcba833_003b7ec4(((void *) object3) + 224, frame.f_50);
    fvalue2 = (float) gen_callee_2bc7a1_003b7ec4(((void *) object3) + 236, value6 + 0x50);
    object3->f_144 = GenAddF(fvalue4, fvalue2);
    object3->f_14c = ((frame.f_44 & 0xfff) | ((frame.f_48 & 0x3ff) << 0xc)) | 0xffc00000;
    gen_callee_0b260e_003022bc(((void *) object3) + 224, value6, frame.f_4c);
    fvalue = GenBitsF32((u32) 3);
  }
  return gt_fpu_bits(fvalue);
}

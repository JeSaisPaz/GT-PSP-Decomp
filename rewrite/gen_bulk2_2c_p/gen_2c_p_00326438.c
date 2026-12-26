/* GT PSP EBOOT 0x00326438 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00326438(float fvalue, float fvalue2, GenObj_2c_p_arg2_cd63f9 *object3, s32 value4, u32 value5, s8 value6)
{
  GenFrame_00326438 frame;
  u32 word;
  u32 result;
  u32 result2;
  u32 word2;
  u32 *handle;
  u8 *object_bytes = (u8 *) object3;
  result = gen_callee_00325e88(0, object_bytes + 8, value4);
  result = result ^ value5;
  object3->f_4 = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
  result2 = gen_callee_0031acc8();
  result = (result2 >> 8) & 0xff;
  word = (result2 >> 0x10) & 0xff;
  frame.f_9fc = (((result2 << 0x18) | (result << 0x10)) | (word << 8)) | (result2 >> 0x18);
  word2 = object3->f_4;
  object3->f_0 = frame.f_9fc;
  gen_callee_0031ade0(frame.f_9f8, ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18)) + (((((result2 >> 0x18) << 0x18) | (word << 0x10)) | (result << 8)) | (result2 & 0xff)));
  frame.f_9fc = object3->f_0;
  result = object3->f_4;
  frame.f_a00 = ((((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18)) ^ ((((frame.f_9fc << 0x18) | (((frame.f_9fc >> 8) & 0xff) << 0x10)) | (((frame.f_9fc >> 0x10) & 0xff) << 8)) | (frame.f_9fc >> 0x18));
  handle = &object3->f_4;
  gen_callee_0044bf60(object_bytes + 8, value4, frame.f_9f8, &frame.f_a00);
  gen_callee_00326370(fvalue, handle, value4 + 4, handle, 4);
  if (value6 != '\0')
  {
    result = object3->f_0;
    gen_callee_0031ade0(frame.f_9f8, value5 ^ ((((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18)));
    gen_callee_003263ec(handle, value4 + 4, frame.f_9f8, 0, 0);
  }
  gen_callee_00326370(fvalue2, object3, value4 + 8, object3, 4);
  return;
}

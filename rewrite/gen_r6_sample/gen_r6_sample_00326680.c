/* GT PSP EBOOT 0x00326680 - leaf helper */
#include "gen_r6_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 gen_r6_sample_00326680(float value_float, float value2_float, GenObj_r6_sample_arg2_cd63f9 *object3, s32 value4, u32 value5, s32 value6_word)
{
  s8 value6 = (s8) value6_word;
  GenFrame_00326680 frame;
  s32 word;
  u32 word2;
  u32 state;
  u32 *handle;
  s32 result;
  result = value4 + (-8);
  handle = &object3->f_4;
  gen_callee_00326370(value2_float, object3, value4, object3, 4);
  if (value6 != '\0')
  {
    state = object3->f_0;
    gen_callee_0031ade0(frame.f_13dc, value5 ^ ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)));
    gen_callee_00326634(handle, value4 + (-4), frame.f_13dc, 0, 0);
  }
  gen_callee_00326370(value_float, handle, value4 + (-4), handle, 4);
  frame.f_13dc[0] = object3->f_0;
  state = object3->f_4;
  gen_callee2_0031ade0(frame.f_a14, ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)) + ((((frame.f_13dc[0] << 0x18) | (((frame.f_13dc[0] >> 8) & 0xff) << 0x10)) | (((frame.f_13dc[0] >> 0x10) & 0xff) << 8)) | (frame.f_13dc[0] >> 0x18)));
  frame.f_13dc[0] = object3->f_0;
  state = object3->f_4;
  frame.f_13e0 = ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)) ^ ((((frame.f_13dc[0] << 0x18) | (((frame.f_13dc[0] >> 8) & 0xff) << 0x10)) | (((frame.f_13dc[0] >> 0x10) & 0xff) << 8)) | (frame.f_13dc[0] >> 0x18));
  gen_callee_0044be98(((void *) object3) + 8, result, frame.f_a14, &frame.f_13e0);
  state = object3->f_4;
  value5 = value5 ^ ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18));
  object3->f_4 = (((value5 << 0x18) | (((value5 >> 8) & 0xff) << 0x10)) | (((value5 >> 0x10) & 0xff) << 8)) | (value5 >> 0x18);
  state = gen_callee_00325e88(0, ((void *) object3) + 8, result);
  word2 = object3->f_4;
  word = -1;
  if (state == ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18)))
  {
    word = result;
  }
  return word;
}

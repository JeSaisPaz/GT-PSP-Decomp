/* GT PSP EBOOT 0x004636f0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_004636f0(u32 value, GenObj_t31_arg1_adf6af *object2, GenObj_t31_arg2_8c1e43 *value3, s8 value4, u32 value5)
{
  GenFrame_004636f0 frame;
  u32 result;
  u64 pair;
  u8 word;
  u32 word2;
  word2 = value3->f_c;
  frame.f_3c = object2->f_4;
  frame.f_40 = object2->f_0;
  value3->f_c = (word2 & 0xffffbfa5) | 0x208;
  pair = gen_callee_00463404(value, &frame.f_40, value3, (s32) value4, value5);
  result = (u32) pair;
  word = (u8) (pair >> 0x20);
  value3->f_c = word2;
  frame.f_4c = (((u32) (((u32) ((((u32) frame.f_4c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);
  return (((u64) frame.f_4c) << 32) | ((u32) result);
}

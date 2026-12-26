/* GT PSP EBOOT 0x00462d44 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 gen_r8u_sample_00462d44(u32 value, GenObj_r8u_sample_arg1_adf6af *object2, u32 value3, s8 value4, u32 value5, u32 value6)
{
  GenFrame_00462d44 frame;
  u32 result;
  u64 pair;
  u8 word;
  frame.f_24 = object2->f_4;
  frame.f_28 = object2->f_0;
  pair = gen_callee_00462844(value, &frame.f_28, value3, (s32) value4, 0x4c, value6, value5, value6);
  result = (u32) pair;
  word = (u8) (pair >> 0x20);
  frame.f_2c = (((u32) (((u32) ((((u32) frame.f_2c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);
  return (((u64) frame.f_2c) << 32) | ((u32) result);
}

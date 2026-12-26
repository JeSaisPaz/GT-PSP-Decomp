/* GT PSP EBOOT 0x00461e3c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00461e3c(u32 value, GenObj_t31_arg1_adf6af *object2, s8 value3, u32 value4, s8 value5, void *value6)
{
  GenFrame_00461e3c frame;
  u32 result;
  u64 pair;
  u8 word;
  u8 word2;
  frame.f_24 = object2->f_4;
  frame.f_28 = object2->f_0;
  if (value3 == '\0')
  {
    pair = gen_callee_00461724(value, &frame.f_28, value4, (s32) value5, value6);
    result = (u32) pair;
    word2 = (u8) (pair >> 0x20);
    frame.f_2c = (((u32) (((u32) ((((u32) frame.f_2c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word2) & 255);
    return (((u64) frame.f_2c) << 32) | ((u32) result);
  }
  pair = gen_callee_0046100c(value, &frame.f_28, value4, (s32) value5, value6);
  result = (u32) pair;
  word = (u8) (pair >> 0x20);
  frame.f_2c = (((u32) (((u32) ((((u32) frame.f_2c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);
  return (((u64) frame.f_2c) << 32) | ((u32) result);
}

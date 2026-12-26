/* GT PSP EBOOT 0x004562b4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_004562b4(GenObj_t31_arg0_ced9c0 *object, GenObj_t31_arg1_adf6af *object2, u32 value3, s8 value4, u32 value5, s8 value6, s8 value7)
{
  GenFrame_004562b4 frame;
  u32 result;
  u64 pair;
  u8 word;
  frame.f_24 = object2->f_4;
  frame.f_28 = object2->f_0;
  pair = GT_LOAD_FN(GenVfn_004562b4_1, GT_LOAD_P(GenVt_004562b4_object, object->f_0)->f_8)(object, &frame.f_28, value3, (s32) value4, value5, (s32) value6, (s32) value7);
  result = (u32) pair;
  word = (u8) (pair >> 0x20);
  frame.f_2c = (((u32) (((u32) ((((u32) frame.f_2c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);
  return (((u64) frame.f_2c) << 32) | ((u32) result);
}

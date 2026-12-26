/* GT PSP EBOOT 0x00455380 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00455380(GenObj_t31_arg0_4dd47c *object, GenObj_t31_arg1_adf6af *object2, u8 value3, u32 value4, s8 value5)
{
  GenFrame_00455380 frame;
  u32 result;
  u64 pair;
  u8 word;
  frame.f_24 = object2->f_4;
  frame.f_28 = object2->f_0;
  pair = GT_LOAD_FN(GenVfn_00455380_1, GT_LOAD_P(GenVt_00455380_object, object->f_0)->f_c)(object, &frame.f_28, value3, value4, (s32) value5);
  result = (u32) pair;
  word = (u8) (pair >> 0x20);
  frame.f_2c = (((u32) (((u32) ((((u32) frame.f_2c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);
  return (((u64) frame.f_2c) << 32) | ((u32) result);
}

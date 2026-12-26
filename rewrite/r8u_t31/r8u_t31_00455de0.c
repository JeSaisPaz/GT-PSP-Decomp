/* GT PSP EBOOT 0x00455de0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00455de0(GenObj_t31_arg0_8c798e *object, GenObj_t31_arg1_adf6af *object2, u32 value3, s8 value4)
{
  GenFrame_00455de0 frame;
  u32 result;
  u64 pair;
  u8 word;
  frame.f_24 = object2->f_4;
  frame.f_28 = object2->f_0;
  pair = GT_LOAD_FN(GenVfn_00455de0_1, GT_LOAD_P(GenVt_00455de0_object, object->f_0)->f_24)(object, &frame.f_28, value3, (s32) value4, 0, *((u32 *) (((void *) object) + 0x0)));
  result = (u32) pair;
  word = (u8) (pair >> 0x20);
  frame.f_2c = (((u32) (((u32) ((((u32) frame.f_2c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);
  return (((u64) frame.f_2c) << 32) | ((u32) result);
}

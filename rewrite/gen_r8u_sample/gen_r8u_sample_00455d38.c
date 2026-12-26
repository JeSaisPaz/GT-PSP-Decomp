/* GT PSP EBOOT 0x00455d38 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 gen_r8u_sample_00455d38(GenObj_r8u_sample_arg0_3c5809 *object, GenObj_r8u_sample_arg1_adf6af *object2, u32 value3, s8 value4)
{
  GenFrame_00455d38 frame;
  u32 result;
  u64 pair;
  u8 word;
  frame.f_24 = object2->f_4;
  frame.f_28 = object2->f_0;
  pair = GT_LOAD_FN(GenVfn_00455d38_1, GT_LOAD_P(GenVt_00455d38_object, object->f_0)->f_1c)(object, &frame.f_28, value3, (s32) value4);
  result = (u32) pair;
  word = (u8) (pair >> 0x20);
  frame.f_2c = (((u32) (((u32) ((((u32) frame.f_2c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);
  return (((u64) frame.f_2c) << 32) | ((u32) result);
}

/* GT PSP EBOOT 0x00435c2c - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 gen_r8u_sample_00435c2c(GenObj_r8u_sample_arg0_e0c503 *object)
{
  GenFrame_00435c2c frame;
  u32 word;
  s32 offset;
  u32 word2;
  u32 word3;
  s32 word4;
  u32 word5;
  u32 word6;
  u32 word7;
  offset = GT_LOAD_FN(GenVfn_00435c2c_1, GT_LOAD_P(GenVt_00435c2c_object, object->f_0)->f_108)(object, frame.f_20, 8);
  word6 = 0;
  word7 = 0;
  if (offset == 8)
  {
    offset = 0;
    do
    {
      word4 = 7 - offset;
      if (object->f_24 == 0)
      {
        word4 = offset;
      }
      word5 = word4 << 3;
      word2 = ((u32) frame.f_20[offset]) << (word5 & 0x1f);
      word3 = word2;
      word = (u32) ((u8) ((frame.f_20[offset] >> 1) >> ((~word5) & 0x1f)));
      if ((word5 & 0x20) != 0)
      {
        word3 = 0;
        word = word2;
      }
      word6 = word6 | word3;
      word7 = word7 | word;
      offset = offset + 1;
    }
    while (offset != 8);
  }
  return (((u64) word7) << 32) | ((u32) word6);
}

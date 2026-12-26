/* GT PSP EBOOT 0x00433bb4 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_00433bb4(GenObj_t30_arg0_f18b2d *object, u32 value2, u32 value3, s32 value4)
{
  GenFrame_00433bb4 frame;
  u8 word;
  s32 word2;
  u32 word3;
  u8 *handle;
  s32 offset;
  s32 state;
  (void) value2;
  state = object->f_1c;
  offset = 0;
  do
  {
    word2 = 7 - offset;
    if (state == 0)
    {
      word2 = offset;
    }
    word3 = word2 << 3;
    handle = ((void *) frame.f_20) + offset;
    word = ((u8) ((value4 << 1) << ((~word3) & 0x1f))) | ((u8) (value3 >> (word3 & 0x1f)));
    if ((word3 & 0x20) != 0)
    {
      word = (u8) (value4 >> (word3 & 0x1f));
    }
    offset = offset + 1;
    *handle = word;
  }
  while (offset != 8);
  return GT_LOAD_FN(GenVfn_00433bb4_1, GT_LOAD_P(GenVt_00433bb4_object, object->f_0)->f_108)(object, frame.f_20, 8);
}

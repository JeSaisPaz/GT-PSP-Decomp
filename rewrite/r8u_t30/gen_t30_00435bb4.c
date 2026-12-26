/* GT PSP EBOOT 0x00435bb4 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_t30_00435bb4(GenObj_t30_arg0_69aaf8 *object)
{
  GenFrame_00435bb4 frame;
  s32 state;
  u8 *handle;
  u32 word;
  u32 offset;
  u32 word2;
  state = GT_LOAD_FN(GenVfn_00435bb4_1, GT_LOAD_P(GenVt_00435bb4_object, object->f_0)->f_108)(object, frame.f_20, 4);
  word2 = 0;
  if (state == 4)
  {
    offset = 0;
    do
    {
      handle = ((void *) frame.f_20) + offset;
      word = 3 - offset;
      if (object->f_24 == 0)
      {
        word = offset;
      }
      offset = offset + 1;
      word2 = word2 | (((u32) (*handle)) << ((word & 3) << 3));
    }
    while (offset != 4);
  }
  return word2;
}

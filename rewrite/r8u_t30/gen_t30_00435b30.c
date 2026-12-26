/* GT PSP EBOOT 0x00435b30 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 gen_t30_00435b30(GenObj_t30_arg0_8f7888 *object)
{
  GenFrame_00435b30 frame;
  s32 state;
  u8 *handle;
  u32 word;
  s32 word2;
  u32 offset;
  state = GT_LOAD_FN(GenVfn_00435b30_1, GT_LOAD_P(GenVt_00435b30_object, object->f_0)->f_108)(object, frame.f_20, 2);
  word2 = 0;
  if (state == 2)
  {
    word2 = 0;
    offset = 0;
    do
    {
      handle = ((void *) frame.f_20) + offset;
      word = 1 - offset;
      if (object->f_24 == 0)
      {
        word = offset;
      }
      offset = offset + 1;
      word2 = (s32) ((s16) (((u16) word2) | (((u16) (*handle)) << ((word & 3) << 3))));
    }
    while (offset != 2);
  }
  return word2;
}

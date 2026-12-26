/* GT PSP EBOOT 0x00433b5c - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r8u_sample_00433b5c(GenObj_r8u_sample_arg0_4c70e9 *object, s32 value2)
{
  GenFrame_00433b5c frame;
  u32 word;
  u8 *handle;
  u32 offset;
  s32 state;
  state = object->f_1c;
  offset = 0;
  do
  {
    word = 3 - offset;
    if (state == 0)
    {
      word = offset;
    }
    handle = ((void *) frame.f_20) + offset;
    offset = offset + 1;
    *handle = (s8) (value2 >> ((word & 3) << 3));
  }
  while (offset != 4);
  return GT_LOAD_FN(GenVfn_00433b5c_1, GT_LOAD_P(GenVt_00433b5c_object, object->f_0)->f_108)(object, frame.f_20, 4);
}

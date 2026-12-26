/* GT PSP EBOOT 0x00433c64 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_00433c64(GenObj_t30_arg0_8068dd *object, u32 value2)
{
  GenFrame_00433c64 frame;
  u32 word;
  u8 *handle;
  u32 offset;
  s32 state;
  state = object->f_1c;
  offset = 0;
  do
  {
    word = 1 - offset;
    if (state == 0)
    {
      word = offset;
    }
    handle = ((void *) frame.f_20) + offset;
    offset = offset + 1;
    *handle = (s8) (((s32) (value2 & 0xffff)) >> ((word & 3) << 3));
  }
  while (offset != 2);
  return GT_LOAD_FN(GenVfn_00433c64_1, GT_LOAD_P(GenVt_00433c64_object, object->f_0)->f_108)(object, frame.f_20, 2);
}

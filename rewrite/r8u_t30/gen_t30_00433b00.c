/* GT PSP EBOOT 0x00433b00 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_00433b00(GenObj_t30_arg0_6f6bef *object, s16 value2)
{
  GenFrame_00433b00 frame;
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
    *handle = (s8) (((s32) value2) >> ((word & 3) << 3));
  }
  while (offset != 2);
  return GT_LOAD_FN(GenVfn_00433b00_1, GT_LOAD_P(GenVt_00433b00_object, object->f_0)->f_108)(object, frame.f_20, 2);
}

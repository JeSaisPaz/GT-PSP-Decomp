/* GT PSP EBOOT 0x00435af8 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 gen_t30_00435af8(GenObj_t30_arg0_0578a1 *object)
{
  GenFrame_00435af8 frame;
  s32 state;
  s32 word;
  state = GT_LOAD_FN(GenVfn_00435af8_1, GT_LOAD_P(GenVt_00435af8_object, object->f_0)->f_108)(object, frame.f_20, 1);
  word = (s32) frame.f_20[0];
  if (state != 1)
  {
    word = 0;
  }
  return word;
}

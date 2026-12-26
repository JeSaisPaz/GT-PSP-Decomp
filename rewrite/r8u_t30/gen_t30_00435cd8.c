/* GT PSP EBOOT 0x00435cd8 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_t30_00435cd8(GenObj_t30_arg0_fea38a *object)
{
  GenFrame_00435cd8 frame;
  s32 state;
  state = GT_LOAD_FN(GenVfn_00435cd8_1, GT_LOAD_P(GenVt_00435cd8_object, object->f_0)->f_108)(object, frame.f_20, 1);
  if (state != 1)
  {
    frame.f_20[0] = 0;
  }
  return (u8) (frame.f_20[0]);
}

/* GT PSP EBOOT 0x00433c38 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_00433c38(GenObj_t30_arg0_189984 *object, u8 value2)
{
  GenFrame_00433c38 frame;
  frame.f_20[0] = value2;
  return GT_LOAD_FN(GenVfn_00433c38_1, GT_LOAD_P(GenVt_00433c38_object, object->f_0)->f_108)(object, frame.f_20, 1);
}

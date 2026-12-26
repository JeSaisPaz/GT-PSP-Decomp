/* GT PSP EBOOT 0x0005a7dc - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005a7dc(GenObj_front_04_arg0_174c92 *object)
{
  s32 state;
  while (state = gen_callee_7fa39e_000d5fac(gt_ptr_from_u32(GT_LOAD_P(GenObj_front_04_GenObjNest_0005a7dc_1, object->f_0)->f_5ac)), state == 0)
  {
    gen_callee_1bd57e_0032a2b8(1000);
  }

  return (u8) (state);
}

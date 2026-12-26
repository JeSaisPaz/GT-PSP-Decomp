/* GT PSP EBOOT 0x00265844 - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r5_up22_00265844(GenObj_up22_arg0_ca69d5 *value)
{
  GenFrame_00265844 frame;
  frame.f_20[0] = 0;
  return gen_callee_27d7c2_fix2d8310_0029bcd8(GT_LOAD_P(GenObj_up22_GenObjNest_00265844_1, value->f_14)->f_4, frame.f_20);
}

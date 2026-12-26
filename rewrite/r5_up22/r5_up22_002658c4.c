/* GT PSP EBOOT 0x002658c4 - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u64 r5_up22_002658c4(GenObj_up22_arg0_1e0708 *value)
{
  GenFrame_002658c4 frame;
  frame.f_20[0] = 0;
  return gen_callee_3df643_fix3be203_0029b9cc(GT_LOAD_P(GenObj_up22_GenObjNest_002658c4_1, value->f_14)->f_4, frame.f_20);
}

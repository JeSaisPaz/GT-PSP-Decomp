/* GT PSP EBOOT 0x00085cf0 - leaf helper */
#include "gen_sg2_b4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u64 gen_sg2_b4_00085cf0(GenObj_sg2_b4_arg0_54fca3 *object)
{
  GenFrame_00085cf0 frame;
  frame.f_30 = GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00085cf0_1, object->f_0)->f_0;
  frame.f_2c = 0;
  frame.f_34 = ((u32 *) GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00085cf0_1, object->f_0))[1];
  frame.f_3c = 1;
  frame.f_40 = 0x20;
  frame.f_38 = 0;
  return gen_callee_53ec8d_003a656c(&frame.f_30, &frame.f_38, &frame.f_40);
}

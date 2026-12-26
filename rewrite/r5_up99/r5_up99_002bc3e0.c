/* GT PSP EBOOT 0x002bc3e0 - leaf helper */
#include "r5_up99.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up99_002bc3e0(GenObj_up99_arg0_a12e86 *value, u32 value2, u32 value3, s8 value4)
{
  GenFrame_002bc3e0 frame;
  u32 result;
  if (value4 == '\0')
  {
    frame.f_20 = value2;
    frame.f_1c = value3;
    result = gen_callee_ea30b7_00308650(GT_LOAD_P(GenObj_up99_GenObjNest_002bc3e0_1, value->f_8)->f_54, &frame.f_20);
    value->f_1c = result;
  }
  else
  {
    result = gen_callee_322c0e_0031154c(GT_LOAD_P(GenObj_up99_GenObjNest_002bc3e0_1, value->f_8)->f_54, value2, value3);
    value->f_1c = result;
  }
  return (~value->f_1c) >> 0x1f;
}

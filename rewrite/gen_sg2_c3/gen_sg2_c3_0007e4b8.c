/* GT PSP EBOOT 0x0007e4b8 - leaf helper */
#include "gen_sg2_c3.h"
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

void gen_sg2_c3_0007e4b8(float value_float, GenObj_sg2_c3_arg1_b01542 *value2)
{
  u32 value = gt_fpu_bits(value_float);
  gen_callee_8576b0_0007e44c(GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007e4b8_1, value2->f_c), value2->f_8);
  GT_LOAD_P(GenObj_sg2_c3_GenObjNest_0007e4b8_1, value2->f_c)->f_16f8 = value;
  return;
}

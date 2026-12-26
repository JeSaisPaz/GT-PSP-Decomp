/* GT PSP EBOOT 0x0031328c - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_0031328c(GenObj_r6_sample_arg0_102374 *value)
{
  GenFrame_0031328c frame;
  gen_callee_00308c04(frame.f_130);
  value->f_19f8 = 0xffffffff;
  GT_STORE_P(value->f_19e0 , frame.f_130);
  value->f_19dc = 0;
  value->f_19fc = 0;
  value->f_19f0 = 0;
  value->f_19ec = 0;
  gen_callee_00324c74(((void *) value) + 0x18d4);
  gen_callee_00324c74(((void *) value) + 0x1900);
  gen_callee_00324c74(((void *) value) + 0x192c);
  gen_callee_00324c74(((void *) value) + 0x1958);
  gen_callee_00324c74(((void *) value) + 0x1984);
  gen_callee_00324c74(((void *) value) + 0x19b0);
  gen_callee_00308808(frame.f_130);
  return;
}

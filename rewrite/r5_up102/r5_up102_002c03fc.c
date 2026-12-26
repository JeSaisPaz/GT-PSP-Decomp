/* GT PSP EBOOT 0x002c03fc - leaf helper */
#include "r5_up102.h"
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

void r5_up102_002c03fc(GenObj_up102_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d2690);
  gen_callee_f9bc72_00308808(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004d2718);
  gen_callee_b738e8_00360654(object);
  return;
}

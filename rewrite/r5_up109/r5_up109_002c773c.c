/* GT PSP EBOOT 0x002c773c - leaf helper */
#include "r5_up109.h"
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

void r5_up109_002c773c(GenObj_up109_arg0_d8495a *source_object)
{
  callee_002bbd0c(source_object, gen_arru8_00573204, gen_arru8_005731d0);
  GT_STORE_P(source_object->f_0 , gen_tbl_004d2a18);
  source_object->f_a4 = 0;
  source_object->f_a5 = 0;
  callee_00324d34(((void *) source_object) + 0xa8);
  return;
}

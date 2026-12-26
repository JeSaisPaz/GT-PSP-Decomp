/* GT PSP EBOOT 0x002b653c - leaf helper */
#include "r5_up93.h"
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

void r5_up93_002b653c(GenObj_up93_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d2018);
  gen_callee_da16fc_00324be0(((void *) object) + 0x14);
  gen_callee_a99b5c_002b7100(object);
  gen_callee_b738e8_00360654(object);
  return;
}

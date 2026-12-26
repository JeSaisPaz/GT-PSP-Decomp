/* GT PSP EBOOT 0x00285f10 - leaf helper */
#include "r5_up34.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up34_00285f10(GenObj_up34_arg0_a31912 *object, void *value2)
{
  gen_callee_d357c2_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b3218);
  gen_callee_87e217_00384f44(((void *) object) + 0x14, value2);
  return;
}

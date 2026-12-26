/* GT PSP EBOOT 0x00272acc - leaf helper */
#include "r5_up45.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up45_00272acc(GenObj_up45_arg0_7ce545 *source_object)
{
  callee_00257828(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004cfc58);
  source_object->f_10 = 0;
  source_object->f_c = 0;
  return;
}

/* GT PSP EBOOT 0x0029337c - leaf helper */
#include "r5_up78.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up78_0029337c(GenObj_up78_arg0_007e5f *source_object, u8 source)
{
  callee_00272acc(source_object);
  source_object->f_14 = source;
  GT_STORE_P(source_object->f_0 , gen_tbl_004b8c00);
  return;
}

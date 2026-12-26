/* GT PSP EBOOT 0x0026d7ec - leaf helper */
#include "r5_up40.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up40_0026d7ec(GenObj_up40_arg0_28c364 *source_object, void *source)
{
  callee_00272acc(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004c9748);
  callee_0026de28(((void *) source_object) + 0x14, source);
  source_object->f_18 = 0;
  source_object->f_20 = 0;
  source_object->f_1c = 0;
  return;
}

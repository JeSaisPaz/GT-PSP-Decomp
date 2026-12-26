/* GT PSP EBOOT 0x0029163c - leaf helper */
#include "r5_up76.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up76_0029163c(GenObj_up76_arg0_6b3770 *source_object)
{
  GT_STORE_P(source_object->f_0 , gen_tbl_004ba0e0);
  if (source_object->f_14 != 0)
  {
    callee_8940b3_00331254(source_object->f_14);
  }
  return callee_002740b0(source_object);
}

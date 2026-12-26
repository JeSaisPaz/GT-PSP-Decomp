/* GT PSP EBOOT 0x0027c37c - leaf helper */
#include "r5_up50.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up50_0027c37c(GenObj_up50_arg0_a31912 *source_object)
{
  GT_STORE_P(source_object->f_0 , gen_tbl_004d0120);
  return callee_00259638(source_object);
}

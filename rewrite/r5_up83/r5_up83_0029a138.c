/* GT PSP EBOOT 0x0029a138 - leaf helper */
#include "r5_up83.h"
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

void r5_up83_0029a138(GenObj_up83_arg0_c3bcae *source_object, u32 source)
{
  callee_0029a820(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004d08e0);
  source_object->f_20 = source;
  source_object->f_24 = 0;
  return;
}

/* GT PSP EBOOT 0x0026924c - leaf helper */
#include "r5_up25.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up25_0026924c(GenObj_up25_arg0_a31912 *source_object, void *source)
{
  callee_00272acc(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004b3328);
  callee_87e217_00384f44(((void *) source_object) + 0x14, source);
  return;
}

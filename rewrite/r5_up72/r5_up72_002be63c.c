/* GT PSP EBOOT 0x002be63c - leaf helper */
#include "r5_up72.h"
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

void r5_up72_002be63c(GenObj_up72_arg0_c6f612 *source_object)
{
  source_object->f_20 = source_object->f_20 & 0xfffffffc;
  GT_STORE_P(source_object->f_0_ptr3 , (void *) gen_tbl_004d25f0);
  source_object->f_8 = 0;
  source_object->f_c = 0;
  source_object->f_10 = 0;
  source_object->f_14 = 0;
  source_object->f_18 = 0;
  source_object->f_1c = 0;
  return;
}

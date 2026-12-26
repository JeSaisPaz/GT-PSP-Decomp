/* GT PSP EBOOT 0x002ad37c - leaf helper */
#include "r5_up62.h"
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

void r5_up62_002ad37c(GenObj_up62_arg0_007e5f *source_object, u8 source)
{
  callee_00272acc(source_object);
  source_object->f_14 = source;
  GT_STORE_P(source_object->f_0 , gen_tbl_004cf728);
  return;
}

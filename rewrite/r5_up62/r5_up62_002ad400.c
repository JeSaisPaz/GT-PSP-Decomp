/* GT PSP EBOOT 0x002ad400 - leaf helper */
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

void r5_up62_002ad400(GenObj_up62_arg0_007e5f *source_object, GenObj_up62_arg1_13f2c0 *source)
{
  callee_002742d8(source_object, source);
  source_object->f_14 = source->f_14;
  GT_STORE_P(source_object->f_0 , gen_tbl_004cf728);
  return;
}

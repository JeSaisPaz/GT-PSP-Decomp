/* GT PSP EBOOT 0x002af560 - leaf helper */
#include "r5_up64.h"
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

void r5_up64_002af560(GenObj_up64_arg0_54a707 *source_object, u32 source, u32 input, u32 target)
{
  callee_0029a820(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004d1768);
  source_object->f_20 = source;
  source_object->f_24 = input;
  source_object->f_28 = target;
  source_object->f_2c = 0;
  return;
}

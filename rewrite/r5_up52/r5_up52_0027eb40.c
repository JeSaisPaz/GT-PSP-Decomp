/* GT PSP EBOOT 0x0027eb40 - leaf helper */
#include "r5_up52.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up52_0027eb40(GenObj_up52_arg0_5cf40f *source_object, GenObj_up52_arg1_f809e4 *source)
{
  u32 flags;
  callee_002742d8(source_object, source);
  flags = source->f_1c;
  source_object->f_18 = source->f_18;
  source_object->f_1c = flags;
  GT_STORE_P(source_object->f_0 , gen_tbl_004b7d00);
  return;
}

/* GT PSP EBOOT 0x0027eaa0 - leaf helper */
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

void r5_up52_0027eaa0(GenObj_up52_arg0_5cf40f *source_object, u32 source, u32 input, u32 target)
{
  (void) source;
  callee_00272acc(source_object);
  source_object->f_18 = input;
  source_object->f_1c = target;
  GT_STORE_P(source_object->f_0 , gen_tbl_004b7d00);
  return;
}

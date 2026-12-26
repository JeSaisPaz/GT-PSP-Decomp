/* GT PSP EBOOT 0x002aa358 - leaf helper */
#include "r5_up59.h"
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

void *r5_up59_002aa358(void *source, GenObj_up59_arg1_756efd *input)
{
  GenFrame_002aa358 frame;
  GT_STORE_P(frame.f_20[0] , (void *) GT_LOAD_P(u8, input->f_c));
  if ((GT_LOAD_P(GenObj_up59_GenObjNest_002aa358_1, frame.f_20[0]) == 0) || (GT_LOAD_P(GenObj_up59_GenObjNest_002aa358_1, frame.f_20[0])->f_4 == 0))
  {
    GT_STORE_P(frame.f_20[0] , 0);
  }
  callee_002aa320(source, frame.f_20);
  return source;
}

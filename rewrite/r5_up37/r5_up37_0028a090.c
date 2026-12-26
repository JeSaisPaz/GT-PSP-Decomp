/* GT PSP EBOOT 0x0028a090 - leaf helper */
#include "r5_up37.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up37_0028a090(GenObj_up37_arg0_cb635c *source)
{
  void *data_ptr;
  callee_00289fc8(source);
  data_ptr = GT_LOAD_P(void, source->f_58);
  callee_cc9125_00358094(data_ptr);
  callee_5f5d22_00257c54(data_ptr, 0xc, 4);
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a090_1, source->f_60)->f_8 = GT_LOAD_P(GenObj_up37_GenObjNest_0028a090_1, source->f_60)->f_8 + (-1);
  return;
}

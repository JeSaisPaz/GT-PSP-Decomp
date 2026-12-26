/* GT PSP EBOOT 0x0029a7cc - leaf helper */
#include "r5_up84.h"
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

GenObj_up84_arg0_dcd9be *r5_up84_0029a7cc(GenObj_up84_arg0_dcd9be *source, void *input)
{
  u32 outcome;
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, source->f_20);
  outcome = callee_0fe562_00331f60(input);
  callee_2c3978_003ead1c(data_ptr, input, outcome);
  return source;
}

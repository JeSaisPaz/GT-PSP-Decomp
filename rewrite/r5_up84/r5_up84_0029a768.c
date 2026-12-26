/* GT PSP EBOOT 0x0029a768 - leaf helper */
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

GenObj_up84_arg0_dcd9be *r5_up84_0029a768(GenObj_up84_arg0_dcd9be *source, u32 input, u32 target, u32 payload)
{
  GenFrame_0029a768 frame;
  u32 outcome;
  void *data_ptr;
  (void) input;
  callee_0033367c(frame.f_50, 0x40, gen_str_004ae720, payload, target, payload);
  data_ptr = GT_LOAD_P(void, source->f_20);
  outcome = callee_b6f245_00331f60(frame.f_50);
  callee_2c3978_003ead1c(data_ptr, frame.f_50, outcome);
  return source;
}

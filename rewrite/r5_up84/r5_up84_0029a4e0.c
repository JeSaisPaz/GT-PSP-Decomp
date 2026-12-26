/* GT PSP EBOOT 0x0029a4e0 - leaf helper */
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

GenObj_up84_arg0_dcd9be *r5_up84_0029a4e0(GenObj_up84_arg0_dcd9be *source, s16 input)
{
  GenFrame_0029a4e0 frame;
  u32 outcome;
  void *data_ptr;
  callee_140fe2_00333640(frame.f_30, gen_arru8_004ae700, (s32) input);
  data_ptr = GT_LOAD_P(void, source->f_20);
  outcome = callee_b6f245_00331f60(frame.f_30);
  callee_2c3978_003ead1c(data_ptr, frame.f_30, outcome);
  return source;
}

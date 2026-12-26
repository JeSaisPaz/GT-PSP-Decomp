/* GT PSP EBOOT 0x00296048 - leaf helper */
#include "r5_up81.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up81_00296048(u32 source, GenObj_up81_arg1_23e5b5 *input, u32 *source_object)
{
  u32 outcome;
  outcome = callee_00294cdc(input, *source_object, 0, (input->f_18 - input->f_14) >> 2);
  callee_00281b1c(source, outcome);
  return source;
}

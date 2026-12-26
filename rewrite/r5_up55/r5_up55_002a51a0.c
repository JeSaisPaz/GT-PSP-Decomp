/* GT PSP EBOOT 0x002a51a0 - leaf helper */
#include "r5_up55.h"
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

void *r5_up55_002a51a0(GenObj_up55_arg0_2111a3 *source, u32 input, u32 target, u32 payload)
{
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, source->f_4);
  if (data_ptr == 0)
  {
    callee_00257b7c(gen_str_004af0b0);
  }
  return callee_0042d374(data_ptr, input, target, payload);
}

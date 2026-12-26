/* GT PSP EBOOT 0x002a53f0 - leaf helper */
#include "r5_up56.h"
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

void *r5_up56_002a53f0(GenObj_up56_arg0_2111a3 *source, s16 input)
{
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, source->f_4);
  if (data_ptr == 0)
  {
    callee_00257b7c(gen_str_004af0b0);
  }
  return callee_0042d31c(data_ptr, (s32) input);
}

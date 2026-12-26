/* GT PSP EBOOT 0x00293484 - leaf helper */
#include "r5_up78.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up78_arg0_13f2c0 *r5_up78_00293484(GenObj_up78_arg0_13f2c0 *source, GenObj_up78_arg0_13f2c0 *input)
{
  if (source != input)
  {
    callee_002741d4(source, input);
    source->f_14 = input->f_14;
  }
  return source;
}

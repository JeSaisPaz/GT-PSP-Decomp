/* GT PSP EBOOT 0x00293728 - leaf helper */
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

void *r5_up78_00293728(void *source, GenObj_up78_arg1_13f2c0 *input)
{
  GenFrame_00293728 frame;
  s8 *data_ptr;
  data_ptr = gen_arrs8_004ae2f8;
  if (input->f_14 == '\0')
  {
    data_ptr = (void *) gen_str_004ae300;
  }
  callee_00381eb8(source, data_ptr, frame.f_20);
  return source;
}

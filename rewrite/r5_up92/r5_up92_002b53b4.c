/* GT PSP EBOOT 0x002b53b4 - leaf helper */
#include "r5_up92.h"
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

u32 r5_up92_002b53b4(GenObj_up92_arg0_db53c6 *value)
{
  if (value->f_c != '\0')
  {
    gen_callee_8940b3_00331254(value->f_4);
    value->f_8 = 0;
    value->f_4 = 0;
    value->f_c = 0;
  }
  value->f_d = 0;
}

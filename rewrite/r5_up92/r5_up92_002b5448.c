/* GT PSP EBOOT 0x002b5448 - leaf helper */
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

u32 r5_up92_002b5448(GenObj_up92_arg0_f59707 *value, s32 value2)
{
  u32 result;
  u32 result2;
  result2 = 0;
  result = (value2 + 0xfU) & 0xfffffff0;
  if (value->f_4 == 0)
  {
    result2 = gen_callee_c42b20_003274d8(0x10, result);
    value->f_8 = result;
    value->f_4_u32 = result2;
  }
  return result2;
}

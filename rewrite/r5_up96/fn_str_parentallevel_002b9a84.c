/* GT PSP EBOOT 0x002b9a84 - leaf helper */
#include "r5_up96.h"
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

u32 fn_str_parentallevel_002b9a84(void)
{
  if (gen_u8_004fbb04 == '\0')
  {
    gen_u8_004fbb04 = '\x01';
    gen_data_004fbb08 = gen_callee_ad8f04_00319860(gen_str_004b04dc, 0xffffffff);
  }
  return gen_data_004fbb08;
}

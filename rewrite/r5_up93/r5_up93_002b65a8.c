/* GT PSP EBOOT 0x002b65a8 - leaf helper */
#include "r5_up93.h"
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

u32 *r5_up93_002b65a8(u32 value, void *value2)
{
  s32 state;
  u32 *handle;
  state = gen_callee_83afe4_00331fd8(value2, gen_arru8_004b0328);
  handle = 0;
  if (state == 0)
  {
    handle = gen_arru32_004fba8c;
    gen_data_004fba90 = 0;
    gen_data_004fba8c = value;
  }
  return handle;
}

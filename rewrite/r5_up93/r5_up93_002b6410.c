/* GT PSP EBOOT 0x002b6410 - leaf helper */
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

void *r5_up93_002b6410(u32 value, u32 value2)
{
  u32 result;
  (void) value;
  result = gen_callee_86deb3_002cfc38(value);
  return gt_ptr_from_u32(gen_callee_bac17a_002cfcb0(result, value2));
}

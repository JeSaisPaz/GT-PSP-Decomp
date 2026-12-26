/* GT PSP EBOOT 0x002b9db0 - leaf helper */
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

void *fn_str_zzzz_99999_002b9db0(void)
{
  if (gen_data_004fbb4c != 0)
  {
    return gt_ptr_from_u32(gen_data_004fbb4c);
  }
  if (GT_LOAD_P(void, gen_ptr_004fbb50) == 0)
  {
    GT_STORE_P(gen_ptr_004fbb50 , (GT_PTR32(void) *) gen_callee_5d7dad_003197f0(gen_str_004b05f8, gen_str_004b060c));
  }
  return GT_LOAD_P(void, gen_ptr_004fbb50);
}

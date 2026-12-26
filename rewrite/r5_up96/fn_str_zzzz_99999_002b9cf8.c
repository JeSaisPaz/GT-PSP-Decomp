/* GT PSP EBOOT 0x002b9cf8 - leaf helper */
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

void *fn_str_zzzz_99999_002b9cf8(void)
{
  if (gen_data_004fbb3c != 0)
  {
    return gt_ptr_from_u32(gen_data_004fbb3c);
  }
  if (GT_LOAD_P(void, gen_ptr_004fbb40) == 0)
  {
    GT_STORE_P(gen_ptr_004fbb40 , (GT_PTR32(void) *) gen_callee_5d7dad_003197f0(gen_str_004b05b4, gen_str_004b05c8));
  }
  return GT_LOAD_P(void, gen_ptr_004fbb40);
}

/* GT PSP EBOOT 0x002b99fc - leaf helper */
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

void *fn_str_no_application_002b99fc(void)
{
  if (GT_LOAD_P(void, gen_ptr_004fbafc) == 0)
  {
    GT_STORE_P(gen_ptr_004fbafc , (GT_PTR32(void) *) gen_callee_5d7dad_003197f0(gen_str_004b04a4, gen_str_004b04b8));
  }
  return GT_LOAD_P(void, gen_ptr_004fbafc);
}

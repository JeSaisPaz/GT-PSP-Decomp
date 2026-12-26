/* GT PSP EBOOT 0x002b9864 - leaf helper */
#include "r5_up95.h"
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

void *fn_str_versionuser_002b9864(void)
{
  if (GT_LOAD_P(void, gen_ptr_004fbae4) == 0)
  {
    GT_STORE_P(gen_ptr_004fbae4 , (GT_PTR32(void) *) callee_003197f0(gen_str_004b03fc, gen_str_004b0408));
  }
  return GT_LOAD_P(void, gen_ptr_004fbae4);
}

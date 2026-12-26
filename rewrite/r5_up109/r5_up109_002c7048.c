/* GT PSP EBOOT 0x002c7048 - leaf helper */
#include "r5_up109.h"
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

void r5_up109_002c7048(GenObj_up109_arg0_416fd1 *source_object)
{
  u32 outcome;
  s32 status;
  outcome = callee_be4eff_0035e344(1);
  source_object->f_0 = outcome;
  if ((gen_u8_005731a8 == '\0') && ((status = callee_0036041c(gen_arrs8_005731a8), status != 0)))
  {
    GT_STORE_P(gen_ptr_005731b0 , gen_tbl_004d2940);
    callee_00360494(gen_arru8_005731a8);
  }
  GT_STORE_P(source_object->f_4 , gen_arru8_005731b0);
  return;
}

/* GT PSP EBOOT 0x002b979c - leaf helper */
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

u32 fn_str_compilesvnrevision_002b979c(void)
{
  void *data_ptr;
  s32 status;
  u32 outcome;
  if ((GT_LOAD_P(void, gen_ptr_004fbadc) == 0) && ((GT_STORE_P(gen_ptr_004fbadc , (GT_PTR32(void) *) callee_003197f0(gen_str_004b03d0, gen_arru8_004b03e4)), GT_LOAD_P(void, gen_ptr_004fbadc) == 0)))
  {
    return 0;
  }
  data_ptr = GT_LOAD_P(void, gen_ptr_004fbadc);
  status = callee_00331fd8(GT_LOAD_P(void, gen_ptr_004fbadc), gen_str_004b03e8);
  if (status == 0)
  {
    return 0;
  }
  outcome = callee_00373bfc(data_ptr);
  return outcome;
}

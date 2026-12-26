/* GT PSP EBOOT 0x002c0398 - leaf helper */
#include "r5_up102.h"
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

void r5_up102_002c0398(void)
{
  void *handle;
  if (GT_LOAD_P(void, gen_ptr_004fbcb0) == 0)
  {
    handle = gen_callee_0c0786_0035e344(8);
    gen_callee_81f0c3_002c02fc(handle);
    GT_STORE_P(gen_ptr_004fbcb0 , handle);
    gen_callee_dfd2fa_002bf308(handle);
    return;
  }
  return;
}

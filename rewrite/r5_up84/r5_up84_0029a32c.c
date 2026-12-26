/* GT PSP EBOOT 0x0029a32c - leaf helper */
#include "r5_up84.h"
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

u32 r5_up84_0029a32c(GenObj_up84_arg0_dcd9be *source, u32 input, u32 target)
{
  (void) input;
  callee_94700e_003ead1c(GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) source) + 0x20))), input, target);
  return target;
}

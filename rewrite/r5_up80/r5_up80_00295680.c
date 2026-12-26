/* GT PSP EBOOT 0x00295680 - leaf helper */
#include "r5_up80.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up80_00295680(GenObj_up80_arg0_f10e18 *source, s32 input)
{
  callee_0042a514(GT_LOAD_P(u32, source->f_14), (void *) (((u8 *) GT_LOAD_P(u32, source->f_14)) + (input * 4)), GT_LOAD_P(u32, source->f_18));
  return;
}

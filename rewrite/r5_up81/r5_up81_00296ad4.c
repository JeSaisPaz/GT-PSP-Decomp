/* GT PSP EBOOT 0x00296ad4 - leaf helper */
#include "r5_up81.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up81_00296ad4(GenObj_up81_arg0_e6c0eb *source, s32 input)
{
  if (input < ((source->f_18 - source->f_14) >> 2))
  {
    callee_0042a0ac(&source->f_14, (void *) (((u8 *) GT_LOAD_P(void, source->f_14_ptr)) + (input * 4)));
    return;
  }
  return;
}

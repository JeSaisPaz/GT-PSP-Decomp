/* GT PSP EBOOT 0x002a55e8 - leaf helper */
#include "r5_up56.h"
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

void *r5_up56_002a55e8(void *source, GenObj_up56_arg1_173972 *input, s32 target)
{
  callee_5728a8_00384f44(source, (void *) (((u8 *) GT_LOAD_P(void, input->f_38)) + (target * 4)));
  return source;
}

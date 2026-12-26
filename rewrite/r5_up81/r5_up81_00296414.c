/* GT PSP EBOOT 0x00296414 - leaf helper */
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

void *r5_up81_00296414(void *source, GenObj_up81_arg1_4d9e03 *input, s32 target)
{
  callee_00272abc(source, (void *) (((u8 *) GT_LOAD_P(void, input->f_14)) + (target * 4)));
  return source;
}

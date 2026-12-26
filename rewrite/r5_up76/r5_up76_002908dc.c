/* GT PSP EBOOT 0x002908dc - leaf helper */
#include "r5_up76.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up76_002908dc(void *source, GenObj_up76_arg1_4d9e03 *input, s32 target)
{
  GenFrame_002908dc frame;
  callee_00281b1c(frame.f_20, *((u8 *) ((void *) (((u8 *) GT_LOAD_P(void, input->f_14)) + target))));
  callee_00272abc(source, frame.f_20);
  callee_002579ec(frame.f_20);
  return source;
}

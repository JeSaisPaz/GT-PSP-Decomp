/* GT PSP EBOOT 0x0029bda0 - leaf helper */
#include "r5_up85.h"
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

void *r5_up85_0029bda0(void *source, s32 input)
{
  GenFrame_0029bda0 frame;
  s32 status;
  if (input == 0)
  {
    input = *((s32 *) ((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, gen_ptr_004f2fdc)) + 4)));
  }
  callee_d63559_00381eb8(&frame.f_1c, input, frame.f_1f);
  callee_002692d4(frame.f_18, &frame.f_1c);
  callee_00272abc(source, frame.f_18);
  callee_3403e7_002579ec(frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
  }
  return source;
}

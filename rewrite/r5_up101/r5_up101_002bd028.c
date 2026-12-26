/* GT PSP EBOOT 0x002bd028 - leaf helper */
#include "r5_up101.h"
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

void r5_up101_002bd028(u32 input, u32 target, u32 payload, void *source_object, GenObj_up101_arg2_cd63f9 *source, u32 flag)
{
  GenFrame_002bd028 frame;
  frame.f_30 = 0;
  frame.f_2c = 0;
  frame.f_28 = source->f_0;
  frame.f_24 = source->f_4;
  callee_1e1370_002bcf08(input, target, payload, source_object, &frame.f_30, flag & 0xff);
  return;
}

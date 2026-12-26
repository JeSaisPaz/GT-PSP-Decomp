/* GT PSP EBOOT 0x002bd21c - leaf helper */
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

void r5_up101_002bd21c(u32 source, u32 input, u32 target, GenObj_up101_arg2_cd63f9 *source_object, u32 flag)
{
  GenFrame_002bd21c frame;
  frame.f_30 = 0;
  frame.f_2c = 0;
  frame.f_28 = 0;
  frame.f_24 = 0;
  frame.f_20 = source_object->f_0;
  frame.f_1c = source_object->f_4;
  callee_1e1370_002bcf08(source, input, target, &frame.f_30, &frame.f_28, flag & 0xff);
  return;
}

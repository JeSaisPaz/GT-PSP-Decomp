/* GT PSP EBOOT 0x002952ac - leaf helper */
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

u32 r5_up80_002952ac(u8 *source_object, void *object2)
{
  GenFrame_002952ac frame;
  callee_00294674(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    callee_00257b7c(gen_str_004ae3cc);
  }
  callee_002943f0(&frame.f_20, frame.f_1c[0]);
  if (((void *) source_object) != (&frame.f_20))
  {
    callee_a4acde_00257ad8(source_object, frame.f_20);
  }
  callee_3403e7_002579ec(&frame.f_20);
  return callee_5725f3_002579ec(frame.f_1c);
}

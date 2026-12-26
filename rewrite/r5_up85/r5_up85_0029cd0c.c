/* GT PSP EBOOT 0x0029cd0c - leaf helper */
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

u32 r5_up85_0029cd0c(u32 *source_object, u32 source, s32 *target_object)
{
  GenFrame_0029cd0c frame;
  (void) source;
  if ((*target_object) == 0)
  {
    callee_00281b1c(frame.f_1c, 1);
    if (source_object != frame.f_1c)
    {
      callee_421647_00257ad8(source_object, frame.f_1c[0]);
    }
    return callee_3403e7_002579ec(frame.f_1c);
  }
  else
  {
    callee_00281b1c(&frame.f_20, 0);
    if (source_object != (&frame.f_20))
    {
      callee_a4acde_00257ad8(source_object, frame.f_20);
    }
    return callee_3403e7_002579ec(&frame.f_20);
  }
}

/* GT PSP EBOOT 0x00265144 - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up21_00265144(u32 *source_object)
{
  GenFrame_00265144 frame;
  callee_0026de18(frame.f_20, gen_arrs32_004f2ed8);
  callee_002650e4(frame.f_1c, frame.f_20);
  if (source_object != frame.f_1c)
  {
    callee_00257ad8(source_object, frame.f_1c[0]);
  }
  callee_002579ec(frame.f_1c);
  return callee_002579ec(frame.f_20);
}

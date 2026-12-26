/* GT PSP EBOOT 0x0027deb4 - leaf helper */
#include "r5_up52.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up52_0027deb4(GenObj_up52_arg0_1d2a86 *source)
{
  GenFrame_0027deb4 frame;
  callee_00424648(((void *) source) + 0x14, source->f_1c);
  GT_STORE_P(source->f_24_ptr2 , ((void *) source) + 0x18);
  source->f_28 = 0;
  GT_STORE_P(source->f_20_ptr2 , ((void *) source) + 0x18);
  source->f_1c = 0;
  callee_d4a319_00272aa0(frame.f_20);
  if ((((void *) source) + 0x30) != frame.f_20)
  {
    callee_421647_00257ad8(((void *) source) + 0x30, frame.f_20[0]);
  }
  return callee_3403e7_002579ec(frame.f_20);
}

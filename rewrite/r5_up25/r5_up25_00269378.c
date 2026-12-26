/* GT PSP EBOOT 0x00269378 - leaf helper */
#include "r5_up25.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r5_up25_00269378(u8 *source_object)
{
  GenFrame_00269378 frame;
  callee_90caa8_002692d4(frame.f_20, gen_arru8_004fb348);
  if (((void *) source_object) != frame.f_20)
  {
    callee_421647_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_3403e7_002579ec(frame.f_20);
}

/* GT PSP EBOOT 0x00001bc0 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00001bc0(void)
{
  GenFrame_00001bc0 frame;
  u8 word;
  gen_callee_00257cfc();
  gen_callee2_00297a9c(frame.f_20, gen_arrs32_004f2ed8);
  if ((&word) != ((u8 *) 0x4de8c0))
  {
    gen_callee_00257ad8(gen_arrs32_004de8a0, frame.f_20[0]);
  }
  gen_callee2_002579ec(frame.f_20);
  return;
}

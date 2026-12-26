/* GT PSP EBOOT 0x00381394 - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_00381394(u8 *value)
{
  GenFrame_00381394 frame;
  gen_callee_00297748(frame.f_20, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x14)) != frame.f_20)
  {
    gen_callee_00257ad8(value + 0x14, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}

/* GT PSP EBOOT 0x00420c50 - leaf helper */
#include "gen_bulk2_3d_w.h"

u32 gen_3d_w_00420c50(void *value)
{
  GenFrame_00420c50 frame;
  gen_callee_00420c48(value, frame.f_20);
  return (u8) (frame.f_20[0]);
}

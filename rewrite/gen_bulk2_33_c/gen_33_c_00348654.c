/* GT PSP EBOOT 0x00348654 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_00348654(u32 value, float fvalue2, float fvalue3)
{
  GenFrame_00348654 frame;
  gen_callee_003485c8(frame.f_20, fvalue2, fvalue3);
  gen_callee_00347858(value, frame.f_20);
  return;
}

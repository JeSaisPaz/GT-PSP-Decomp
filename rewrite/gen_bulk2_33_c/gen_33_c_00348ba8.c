/* GT PSP EBOOT 0x00348ba8 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_00348ba8(void *value, float fvalue2, float fvalue3, float fvalue4)
{
  GenFrame_00348ba8 frame;
  gen_callee_00348a94(frame.f_20, fvalue2, fvalue3, fvalue4);
  gen_callee_00347864(value, frame.f_20);
  return;
}

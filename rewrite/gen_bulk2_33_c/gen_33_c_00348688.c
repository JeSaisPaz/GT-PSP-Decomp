/* GT PSP EBOOT 0x00348688 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_00348688(void *value, float fvalue2, float fvalue3)
{
  GenFrame_00348688 frame;
  gen_callee_003485c8(frame.f_20, fvalue2, fvalue3);
  gen_callee_00347864(value, frame.f_20);
  return;
}

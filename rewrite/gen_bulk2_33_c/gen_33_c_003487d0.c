/* GT PSP EBOOT 0x003487d0 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_003487d0(void *value, float fvalue2, float fvalue3, float fvalue4)
{
  GenFrame_003487d0 frame;
  gen_callee_003486bc(frame.f_20, fvalue2, fvalue3, fvalue4);
  gen_callee_00347864(value, frame.f_20);
  return;
}

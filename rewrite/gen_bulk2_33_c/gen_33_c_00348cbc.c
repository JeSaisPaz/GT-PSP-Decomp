/* GT PSP EBOOT 0x00348cbc - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_00348cbc(u32 value, float fvalue2, float fvalue3, float fvalue4)
{
  GenFrame_00348cbc frame;
  gen_callee_00348bdc(frame.f_20, fvalue2, fvalue3, fvalue4);
  gen_callee_00347858(value, frame.f_20);
  return;
}

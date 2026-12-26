/* GT PSP EBOOT 0x00324fdc - leaf helper */
#include "gen_bulk2_2c_p.h"

float gen_2c_p_00324fdc(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5)
{
  float fvalue6;
  fvalue6 = (float) gen_callee_00324e04((fvalue2 - fvalue) - fvalue4, fvalue5 - fvalue4, 1);
  return fvalue + (fvalue3 * (fvalue4 + fvalue6));
}

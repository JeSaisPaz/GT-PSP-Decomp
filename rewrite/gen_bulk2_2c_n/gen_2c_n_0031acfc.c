/* GT PSP EBOOT 0x0031acfc - leaf helper */
#include "gen_bulk2_2c_n.h"

float gen_2c_n_0031acfc(float fvalue)
{
  u32 result;
  float fvalue2;
  result = gen_callee_0031acc8();
  fvalue2 = (float) gen_callee_0031aff8(result);
  return fvalue2 * fvalue;
}
